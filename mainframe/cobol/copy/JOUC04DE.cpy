      * ==================================================================
      * COPYBOOK : JOUC04DE - BALTIC CARGO JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUC04DE.
           05  JOUC-REC-TYPE        PIC X(2).
           05  JOUC-JOURNAL-NO            PIC X(12).
           05  JOUC-CARGO-REF             PIC X(10).
           05  JOUC-VOYAGE-REF            PIC X(16).
           05  JOUC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUC-STATUS-CODE           PIC X(3).
           05  JOUC-SETTLEMENT-DATE       PIC 9(8).
           05  JOUC-SETTLEMENT-DATE-R REDEFINES JOUC-SETTLEMENT-DATE.
               10  JOUC-YYYY  PIC 9(4).
               10  JOUC-MM    PIC 99.
               10  JOUC-DD    PIC 99.
           05  JOUC-PRIORITY              PIC S9(9) COMP.
           05  JOUC-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUC-REMARKS               PIC X(120).
           05  JOUC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUC-VESSEL-NAME           PIC X(40).
           05  JOUC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUC-EXPIRY-DATE           PIC 9(8).
           05  JOUC-EXPIRY-DATE-R REDEFINES JOUC-EXPIRY-DATE.
               10  JOUC-YYYY  PIC 9(4).
               10  JOUC-MM    PIC 99.
               10  JOUC-DD    PIC 99.
           05  JOUC-SURVEYOR-REF          PIC X(12).
           05  JOUC-FILLER          PIC X(18).
