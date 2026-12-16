      * ==================================================================
      * COPYBOOK : SURB030S - IBERIA BROKER SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURB030S.
           05  SURB-REC-TYPE        PIC X(2).
           05  SURB-SURVEYOR-NO           PIC X(12).
           05  SURB-BROKER-REF            PIC X(12).
           05  SURB-EFFECTIVE-DATE        PIC 9(8).
           05  SURB-EFFECTIVE-DATE-R REDEFINES SURB-EFFECTIVE-DATE.
               10  SURB-YYYY  PIC 9(4).
               10  SURB-MM    PIC 99.
               10  SURB-DD    PIC 99.
           05  SURB-INSURED-NAME          PIC X(60).
           05  SURB-CARGO-CLASS           PIC X(4).
           05  SURB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURB-STATUS-CODE           PIC X(3).
           05  SURB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURB-CREATED-TS            PIC X(26).
           05  SURB-LINE-COUNT            PIC S9(9) COMP.
           05  SURB-PERIL-CODE            PIC X(4).
           05  SURB-TREATY-REF            PIC X(12).
           05  SURB-FILLER          PIC X(20).
