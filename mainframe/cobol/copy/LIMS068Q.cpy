      * ==================================================================
      * COPYBOOK : LIMS068Q - AMER1STORAGE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMS068Q.
           05  LIMS-REC-TYPE        PIC X(2).
           05  LIMS-LIMIT-NO              PIC X(12).
           05  LIMS-STORAGE-REF           PIC X(16).
           05  LIMS-STATUS-CODE           PIC X(3).
           05  LIMS-SETTLEMENT-DATE       PIC 9(8).
           05  LIMS-SETTLEMENT-DATE-R REDEFINES LIMS-SETTLEMENT-DATE.
               10  LIMS-YYYY  PIC 9(4).
               10  LIMS-MM    PIC 99.
               10  LIMS-DD    PIC 99.
           05  LIMS-PORT-OF-LOADING       PIC X(5).
           05  LIMS-TREATY-REF            PIC X(12).
           05  LIMS-SURVEYOR-REF          PIC X(12).
           05  LIMS-LINE-COUNT            PIC S9(9) COMP.
           05  LIMS-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMS-CURRENCY-CODE         PIC X(3).
           05  LIMS-EFFECTIVE-DATE        PIC 9(8).
           05  LIMS-EFFECTIVE-DATE-R REDEFINES LIMS-EFFECTIVE-DATE.
               10  LIMS-YYYY  PIC 9(4).
               10  LIMS-MM    PIC 99.
               10  LIMS-DD    PIC 99.
           05  LIMS-QUANTITY              PIC S9(9) COMP.
           05  LIMS-FILLER          PIC X(18).
