// -----------------------------
// Hardcoded login selection
// -----------------------------
char *LoginMode = "AUTO";  // "INTERNAL", "EXTERNAL", or "AUTO"

Action()
{
    // -----------------------------
    // Variable declarations
    // -----------------------------
    int userIndex;
    int lastDigit;
    char finalLoginType[20];
    int groupId;
    char *groupName;

    // -----------------------------
    // Step 1: Get Vuser ID and group info
    // -----------------------------
    lr_whoami(&userIndex, &groupName, &groupId);

    // -----------------------------
    // Step 2: Decide login type
    // -----------------------------
    if(strcmp(LoginMode, "EXTERNAL") == 0)
    {
        strcpy(finalLoginType, "EXTERNAL");
    }
    else if(strcmp(LoginMode, "INTERNAL") == 0)
    {
        strcpy(finalLoginType, "INTERNAL");
    }
    else // AUTO mode: last digit of VuserID
    {
        lastDigit = userIndex % 10;  // get last digit
        if(lastDigit == 1 || lastDigit == 2)
            strcpy(finalLoginType, "EXTERNAL");
        else
            strcpy(finalLoginType, "INTERNAL");
    }

    // -----------------------------
    // Step 3: Logging
    // -----------------------------
    lr_output_message("LoginMode=%s | VuserID=%d | LastDigit=%d | FinalLoginType=%s",
                      LoginMode, userIndex, lastDigit, finalLoginType);





     if (strcmp(finalLoginType, "EXTERNAL") == 0) {

        lr_start_transaction("External_Login");

        lr_output_message("External");
        
         lr_end_transaction("External_Login", LR_AUTO);

    } else {

        lr_start_transaction("Internal_Login");

       lr_output_message("Internal");

        lr_end_transaction("Internal_Login", LR_AUTO);
    
    }


    // -----------------------------
    // Additional Steps (Optional)
    // -----------------------------
    lr_think_time(2);

    return 0;
}


