      * ==================================================================
      * COPYBOOK : VOYM03FO - GULF MARINE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYM03FO.
           05  VOYM-REC-TYPE        PIC X(2).
           05  VOYM-VOYAGE-NO             PIC X(12).
           05  VOYM-MARINE-REF            PIC X(16).
           05  VOYM-CARGO-CLASS           PIC X(4).
           05  VOYM-BROKER-REF            PIC X(14).
           05  VOYM-PRIORITY              PIC S9(9) COMP.
           05  VOYM-CURRENCY-CODE         PIC X(3).
           05  VOYM-CANCELLED-FLAG        PIC X.
           05  VOYM-TREATY-REF            PIC X(12).
           05  VOYM-SURVEYOR-REF          PIC X(12).
           05  VOYM-PORT-OF-LOADING       PIC X(5).
           05  VOYM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYM-UPDATED-TS            PIC X(26).
           05  VOYM-FILLER          PIC X(28).
