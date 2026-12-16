      * ==================================================================
      * COPYBOOK : STAM06XX - NORDIC1MARINE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAM06XX.
           05  STAM-REC-TYPE        PIC X(2).
           05  STAM-STATEMENT-NO          PIC X(12).
           05  STAM-MARINE-REF            PIC X(10).
           05  STAM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAM-UPDATED-TS            PIC X(26).
           05  STAM-CARGO-CLASS           PIC X(4).
           05  STAM-VOYAGE-REF            PIC X(16).
           05  STAM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAM-VESSEL-NAME           PIC X(40).
           05  STAM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAM-REMARKS               PIC X(120).
           05  STAM-LIEN-FLAG             PIC X.
           05  STAM-CURRENCY-CODE         PIC X(3).
           05  STAM-FILLER          PIC X(37).
