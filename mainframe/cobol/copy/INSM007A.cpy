      * ==================================================================
      * COPYBOOK : INSM007A - MARINE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM007A.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSPECTION-NO         PIC X(12).
           05  INSM-MARINE-REF            PIC X(12).
           05  INSM-LINE-COUNT            PIC S9(9) COMP.
           05  INSM-PRIORITY              PIC S9(9) COMP.
           05  INSM-CONTACT-EMAIL         PIC X(80).
           05  INSM-CURRENCY-CODE         PIC X(3).
           05  INSM-EFFECTIVE-DATE        PIC 9(8).
           05  INSM-EFFECTIVE-DATE-R REDEFINES INSM-EFFECTIVE-DATE.
               10  INSM-YYYY  PIC 9(4).
               10  INSM-MM    PIC 99.
               10  INSM-DD    PIC 99.
           05  INSM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSM-PORT-OF-LOADING       PIC X(5).
           05  INSM-UPDATED-TS            PIC X(26).
           05  INSM-FILLER          PIC X(38).
