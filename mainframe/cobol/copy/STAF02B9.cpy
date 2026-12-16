      * ==================================================================
      * COPYBOOK : STAF02B9 - NORDIC FLEET STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAF02B9.
           05  STAF-REC-TYPE        PIC X(2).
           05  STAF-STATEMENT-NO          PIC X(12).
           05  STAF-FLEET-REF             PIC X(10).
           05  STAF-PORT-OF-LOADING       PIC X(5).
           05  STAF-UPDATED-TS            PIC X(26).
           05  STAF-SURVEYOR-REF          PIC X(12).
           05  STAF-BROKER-REF            PIC X(14).
           05  STAF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAF-VOYAGE-REF            PIC X(16).
           05  STAF-CARGO-CLASS           PIC X(4).
           05  STAF-LINE-COUNT            PIC S9(9) COMP.
           05  STAF-PORT-OF-DISCHARGE     PIC X(5).
           05  STAF-FILLER          PIC X(37).
