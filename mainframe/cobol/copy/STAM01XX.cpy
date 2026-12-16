      * ==================================================================
      * COPYBOOK : STAM01XX - AMER MARINE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAM01XX.
           05  STAM-REC-TYPE        PIC X(2).
           05  STAM-STATEMENT-NO          PIC X(12).
           05  STAM-MARINE-REF            PIC X(10).
           05  STAM-INSURED-NAME          PIC X(60).
           05  STAM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAM-PRIORITY              PIC S9(9) COMP.
           05  STAM-VOYAGE-REF            PIC X(16).
           05  STAM-PORT-OF-DISCHARGE     PIC X(5).
           05  STAM-APPROVED-FLAG         PIC X.
           05  STAM-LINE-COUNT            PIC S9(9) COMP.
           05  STAM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAM-EFFECTIVE-DATE        PIC 9(8).
           05  STAM-EFFECTIVE-DATE-R REDEFINES STAM-EFFECTIVE-DATE.
               10  STAM-YYYY  PIC 9(4).
               10  STAM-MM    PIC 99.
               10  STAM-DD    PIC 99.
           05  STAM-CARGO-CLASS           PIC X(4).
           05  STAM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAM-FILLER          PIC X(37).
