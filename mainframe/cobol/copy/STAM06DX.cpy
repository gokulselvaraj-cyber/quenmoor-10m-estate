      * ==================================================================
      * COPYBOOK : STAM06DX - AMER1MARINE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAM06DX.
           05  STAM-REC-TYPE        PIC X(2).
           05  STAM-STATEMENT-NO          PIC X(12).
           05  STAM-MARINE-REF            PIC X(16).
           05  STAM-QUANTITY              PIC S9(9) COMP.
           05  STAM-INSURED-NAME          PIC X(60).
           05  STAM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAM-VESSEL-NAME           PIC X(40).
           05  STAM-CARGO-CLASS           PIC X(4).
           05  STAM-PORT-OF-LOADING       PIC X(5).
           05  STAM-PRIORITY              PIC S9(9) COMP.
           05  STAM-BROKER-REF            PIC X(14).
           05  STAM-EXPIRY-DATE           PIC 9(8).
           05  STAM-EXPIRY-DATE-R REDEFINES STAM-EXPIRY-DATE.
               10  STAM-YYYY  PIC 9(4).
               10  STAM-MM    PIC 99.
               10  STAM-DD    PIC 99.
           05  STAM-CURRENCY-CODE         PIC X(3).
           05  STAM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAM-LIEN-FLAG             PIC X.
           05  STAM-FILLER          PIC X(37).
