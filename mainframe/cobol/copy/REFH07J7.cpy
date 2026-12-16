      * ==================================================================
      * COPYBOOK : REFH07J7 - IBERIA1HULL REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFH07J7.
           05  REFH-REC-TYPE        PIC X(2).
           05  REFH-REFERRAL-NO           PIC X(12).
           05  REFH-HULL-REF              PIC X(16).
           05  REFH-PORT-OF-LOADING       PIC X(5).
           05  REFH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFH-CREATED-BY            PIC X(12).
           05  REFH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFH-LIEN-FLAG             PIC X.
           05  REFH-STATUS-CODE           PIC X(3).
           05  REFH-UPDATED-TS            PIC X(26).
           05  REFH-VOYAGE-REF            PIC X(16).
           05  REFH-PRIORITY              PIC S9(9) COMP.
           05  REFH-FILLER          PIC X(35).
