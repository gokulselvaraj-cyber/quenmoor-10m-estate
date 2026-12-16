      * ==================================================================
      * COPYBOOK : SLIL01R5 - AMER LIABILITY SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIL01R5.
           05  SLIL-REC-TYPE        PIC X(2).
           05  SLIL-SLIP-NO               PIC X(12).
           05  SLIL-LIABILITY-REF         PIC X(12).
           05  SLIL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIL-LIEN-FLAG             PIC X.
           05  SLIL-CARGO-CLASS           PIC X(4).
           05  SLIL-EFFECTIVE-DATE        PIC 9(8).
           05  SLIL-EFFECTIVE-DATE-R REDEFINES SLIL-EFFECTIVE-DATE.
               10  SLIL-YYYY  PIC 9(4).
               10  SLIL-MM    PIC 99.
               10  SLIL-DD    PIC 99.
           05  SLIL-STATUS-CODE           PIC X(3).
           05  SLIL-CREATED-TS            PIC X(26).
           05  SLIL-VOYAGE-REF            PIC X(16).
           05  SLIL-LINE-COUNT            PIC S9(9) COMP.
           05  SLIL-TREATY-REF            PIC X(12).
           05  SLIL-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIL-UPDATED-TS            PIC X(26).
           05  SLIL-FILLER          PIC X(33).
