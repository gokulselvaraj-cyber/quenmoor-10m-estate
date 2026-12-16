      * ==================================================================
      * COPYBOOK : CLAH03W1 - BALTIC HULL CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAH03W1.
           05  CLAH-REC-TYPE        PIC X(2).
           05  CLAH-CLAIM-NO              PIC X(12).
           05  CLAH-HULL-REF              PIC X(16).
           05  CLAH-PORT-OF-LOADING       PIC X(5).
           05  CLAH-BROKER-REF            PIC X(14).
           05  CLAH-VESSEL-NAME           PIC X(40).
           05  CLAH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAH-EXPIRY-DATE           PIC 9(8).
           05  CLAH-EXPIRY-DATE-R REDEFINES CLAH-EXPIRY-DATE.
               10  CLAH-YYYY  PIC 9(4).
               10  CLAH-MM    PIC 99.
               10  CLAH-DD    PIC 99.
           05  CLAH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAH-LIEN-FLAG             PIC X.
           05  CLAH-CURRENCY-CODE         PIC X(3).
           05  CLAH-FILLER          PIC X(17).
