      * ==================================================================
      * COPYBOOK : INSP06RR - NORDIC1PROJECT INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP06RR.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSURED-NO            PIC X(12).
           05  INSP-PROJECT-REF           PIC X(16).
           05  INSP-APPROVED-FLAG         PIC X.
           05  INSP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSP-TREATY-REF            PIC X(12).
           05  INSP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSP-LINE-COUNT            PIC S9(9) COMP.
           05  INSP-QUANTITY              PIC S9(9) COMP.
           05  INSP-COUNTRY-CODE          PIC X(2).
           05  INSP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSP-EXPIRY-DATE           PIC 9(8).
           05  INSP-EXPIRY-DATE-R REDEFINES INSP-EXPIRY-DATE.
               10  INSP-YYYY  PIC 9(4).
               10  INSP-MM    PIC 99.
               10  INSP-DD    PIC 99.
           05  INSP-CREATED-TS            PIC X(26).
           05  INSP-FILLER          PIC X(31).
