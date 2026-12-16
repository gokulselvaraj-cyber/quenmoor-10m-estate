      * ==================================================================
      * COPYBOOK : STAF06R9 - NORDIC1FLEET STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAF06R9.
           05  STAF-REC-TYPE        PIC X(2).
           05  STAF-STATEMENT-NO          PIC X(12).
           05  STAF-FLEET-REF             PIC X(10).
           05  STAF-PORT-OF-LOADING       PIC X(5).
           05  STAF-CREATED-TS            PIC X(26).
           05  STAF-CONTACT-EMAIL         PIC X(80).
           05  STAF-REMARKS               PIC X(120).
           05  STAF-CARGO-CLASS           PIC X(4).
           05  STAF-PRIORITY              PIC S9(9) COMP.
           05  STAF-VOYAGE-REF            PIC X(16).
           05  STAF-FILLER          PIC X(37).
