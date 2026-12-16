      * ==================================================================
      * COPYBOOK : STAF05N9 - APAC1FLEET STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAF05N9.
           05  STAF-REC-TYPE        PIC X(2).
           05  STAF-STATEMENT-NO          PIC X(12).
           05  STAF-FLEET-REF             PIC X(16).
           05  STAF-BROKER-REF            PIC X(14).
           05  STAF-LIEN-FLAG             PIC X.
           05  STAF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAF-CONTACT-EMAIL         PIC X(80).
           05  STAF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAF-PRIORITY              PIC S9(9) COMP.
           05  STAF-CARGO-CLASS           PIC X(4).
           05  STAF-VOYAGE-REF            PIC X(16).
           05  STAF-FILLER          PIC X(37).
