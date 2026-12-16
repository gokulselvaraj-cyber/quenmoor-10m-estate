      * ==================================================================
      * COPYBOOK : VESF037D - IBERIA FLEET VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESF037D.
           05  VESF-REC-TYPE        PIC X(2).
           05  VESF-VESSEL-NO             PIC X(12).
           05  VESF-FLEET-REF             PIC X(12).
           05  VESF-STATUS-CODE           PIC X(3).
           05  VESF-VOYAGE-REF            PIC X(16).
           05  VESF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VESF-APPROVED-FLAG         PIC X.
           05  VESF-PORT-OF-LOADING       PIC X(5).
           05  VESF-EXPIRY-DATE           PIC 9(8).
           05  VESF-EXPIRY-DATE-R REDEFINES VESF-EXPIRY-DATE.
               10  VESF-YYYY  PIC 9(4).
               10  VESF-MM    PIC 99.
               10  VESF-DD    PIC 99.
           05  VESF-TREATY-REF            PIC X(12).
           05  VESF-LINE-COUNT            PIC S9(9) COMP.
           05  VESF-COUNTRY-CODE          PIC X(2).
           05  VESF-CURRENCY-CODE         PIC X(3).
           05  VESF-PRIORITY              PIC S9(9) COMP.
           05  VESF-FILLER          PIC X(17).
