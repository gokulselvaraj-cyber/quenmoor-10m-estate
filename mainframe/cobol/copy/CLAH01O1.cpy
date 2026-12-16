      * ==================================================================
      * COPYBOOK : CLAH01O1 - AMER HULL CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAH01O1.
           05  CLAH-REC-TYPE        PIC X(2).
           05  CLAH-CLAIM-NO              PIC X(12).
           05  CLAH-HULL-REF              PIC X(12).
           05  CLAH-COUNTRY-CODE          PIC X(2).
           05  CLAH-SETTLEMENT-DATE       PIC 9(8).
           05  CLAH-SETTLEMENT-DATE-R REDEFINES CLAH-SETTLEMENT-DATE.
               10  CLAH-YYYY  PIC 9(4).
               10  CLAH-MM    PIC 99.
               10  CLAH-DD    PIC 99.
           05  CLAH-TREATY-REF            PIC X(12).
           05  CLAH-VOYAGE-REF            PIC X(16).
           05  CLAH-CONTACT-EMAIL         PIC X(80).
           05  CLAH-LIEN-FLAG             PIC X.
           05  CLAH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAH-QUANTITY              PIC S9(9) COMP.
           05  CLAH-CREATED-BY            PIC X(12).
           05  CLAH-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAH-PRIORITY              PIC S9(9) COMP.
           05  CLAH-FILLER          PIC X(17).
