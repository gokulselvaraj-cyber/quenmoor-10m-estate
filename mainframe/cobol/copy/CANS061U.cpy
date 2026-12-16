      * ==================================================================
      * COPYBOOK : CANS061U - APAC1STORAGE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANS061U.
           05  CANS-REC-TYPE        PIC X(2).
           05  CANS-CANCELLATION-NO       PIC X(12).
           05  CANS-STORAGE-REF           PIC X(16).
           05  CANS-COUNTRY-CODE          PIC X(2).
           05  CANS-CONTACT-EMAIL         PIC X(80).
           05  CANS-EXPIRY-DATE           PIC 9(8).
           05  CANS-EXPIRY-DATE-R REDEFINES CANS-EXPIRY-DATE.
               10  CANS-YYYY  PIC 9(4).
               10  CANS-MM    PIC 99.
               10  CANS-DD    PIC 99.
           05  CANS-CURRENCY-CODE         PIC X(3).
           05  CANS-QUANTITY              PIC S9(9) COMP.
           05  CANS-TREATY-REF            PIC X(12).
           05  CANS-PORT-OF-LOADING       PIC X(5).
           05  CANS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANS-VESSEL-NAME           PIC X(40).
           05  CANS-FILLER          PIC X(34).
