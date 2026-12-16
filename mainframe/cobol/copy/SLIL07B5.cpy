      * ==================================================================
      * COPYBOOK : SLIL07B5 - IBERIA1LIABILITY SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIL07B5.
           05  SLIL-REC-TYPE        PIC X(2).
           05  SLIL-SLIP-NO               PIC X(12).
           05  SLIL-LIABILITY-REF         PIC X(16).
           05  SLIL-BROKER-REF            PIC X(14).
           05  SLIL-EXPIRY-DATE           PIC 9(8).
           05  SLIL-EXPIRY-DATE-R REDEFINES SLIL-EXPIRY-DATE.
               10  SLIL-YYYY  PIC 9(4).
               10  SLIL-MM    PIC 99.
               10  SLIL-DD    PIC 99.
           05  SLIL-EFFECTIVE-DATE        PIC 9(8).
           05  SLIL-EFFECTIVE-DATE-R REDEFINES SLIL-EFFECTIVE-DATE.
               10  SLIL-YYYY  PIC 9(4).
               10  SLIL-MM    PIC 99.
               10  SLIL-DD    PIC 99.
           05  SLIL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIL-STATUS-CODE           PIC X(3).
           05  SLIL-QUANTITY              PIC S9(9) COMP.
           05  SLIL-LINE-COUNT            PIC S9(9) COMP.
           05  SLIL-APPROVED-FLAG         PIC X.
           05  SLIL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIL-LIEN-FLAG             PIC X.
           05  SLIL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIL-SETTLEMENT-DATE       PIC 9(8).
           05  SLIL-SETTLEMENT-DATE-R REDEFINES SLIL-SETTLEMENT-DATE.
               10  SLIL-YYYY  PIC 9(4).
               10  SLIL-MM    PIC 99.
               10  SLIL-DD    PIC 99.
           05  SLIL-FILLER          PIC X(33).
