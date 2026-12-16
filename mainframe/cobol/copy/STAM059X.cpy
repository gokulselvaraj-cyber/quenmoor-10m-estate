      * ==================================================================
      * COPYBOOK : STAM059X - EMEA1MARINE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAM059X.
           05  STAM-REC-TYPE        PIC X(2).
           05  STAM-STATEMENT-NO          PIC X(12).
           05  STAM-MARINE-REF            PIC X(12).
           05  STAM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAM-CREATED-BY            PIC X(12).
           05  STAM-VOYAGE-REF            PIC X(16).
           05  STAM-CONTACT-EMAIL         PIC X(80).
           05  STAM-LIEN-FLAG             PIC X.
           05  STAM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAM-CARGO-CLASS           PIC X(4).
           05  STAM-CURRENCY-CODE         PIC X(3).
           05  STAM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAM-CANCELLED-FLAG        PIC X.
           05  STAM-FILLER          PIC X(37).
