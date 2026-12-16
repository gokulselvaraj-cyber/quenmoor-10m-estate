      * ==================================================================
      * COPYBOOK : RECC01B8 - APAC CARGO RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECC01B8.
           05  RECC-REC-TYPE        PIC X(2).
           05  RECC-RECOVERY-NO           PIC X(12).
           05  RECC-CARGO-REF             PIC X(12).
           05  RECC-VOYAGE-REF            PIC X(16).
           05  RECC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECC-CARGO-CLASS           PIC X(4).
           05  RECC-PERIL-CODE            PIC X(4).
           05  RECC-LINE-COUNT            PIC S9(9) COMP.
           05  RECC-TREATY-REF            PIC X(12).
           05  RECC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECC-PRIORITY              PIC S9(9) COMP.
           05  RECC-CREATED-TS            PIC X(26).
           05  RECC-INSURED-NAME          PIC X(60).
           05  RECC-FILLER          PIC X(36).
