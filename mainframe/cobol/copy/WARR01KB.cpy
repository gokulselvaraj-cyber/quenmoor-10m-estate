      * ==================================================================
      * COPYBOOK : WARR01KB - APAC REINSURANCE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARR01KB.
           05  WARR-REC-TYPE        PIC X(2).
           05  WARR-WARRANTY-NO           PIC X(12).
           05  WARR-REINSURANCE-REF       PIC X(16).
           05  WARR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARR-PORT-OF-DISCHARGE     PIC X(5).
           05  WARR-EFFECTIVE-DATE        PIC 9(8).
           05  WARR-EFFECTIVE-DATE-R REDEFINES WARR-EFFECTIVE-DATE.
               10  WARR-YYYY  PIC 9(4).
               10  WARR-MM    PIC 99.
               10  WARR-DD    PIC 99.
           05  WARR-QUANTITY              PIC S9(9) COMP.
           05  WARR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARR-TREATY-REF            PIC X(12).
           05  WARR-FILLER          PIC X(27).
