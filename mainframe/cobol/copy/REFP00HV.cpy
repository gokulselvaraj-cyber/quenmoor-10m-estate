      * ==================================================================
      * COPYBOOK : REFP00HV - PROJECT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFP00HV.
           05  REFP-REC-TYPE        PIC X(2).
           05  REFP-REFERRAL-NO           PIC X(12).
           05  REFP-PROJECT-REF           PIC X(16).
           05  REFP-SURVEYOR-REF          PIC X(12).
           05  REFP-TREATY-REF            PIC X(12).
           05  REFP-PORT-OF-LOADING       PIC X(5).
           05  REFP-CREATED-BY            PIC X(12).
           05  REFP-LIEN-FLAG             PIC X.
           05  REFP-BROKER-REF            PIC X(14).
           05  REFP-CREATED-TS            PIC X(26).
           05  REFP-FILLER          PIC X(35).
