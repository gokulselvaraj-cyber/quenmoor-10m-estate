      * ==================================================================
      * COPYBOOK : SLIC04T5 - LEVANT CARGO SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIC04T5.
           05  SLIC-REC-TYPE        PIC X(2).
           05  SLIC-SLIP-NO               PIC X(12).
           05  SLIC-CARGO-REF             PIC X(16).
           05  SLIC-INSURED-NAME          PIC X(60).
           05  SLIC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIC-PRIORITY              PIC S9(9) COMP.
           05  SLIC-REMARKS               PIC X(120).
           05  SLIC-UPDATED-TS            PIC X(26).
           05  SLIC-LIEN-FLAG             PIC X.
           05  SLIC-FILLER          PIC X(33).
