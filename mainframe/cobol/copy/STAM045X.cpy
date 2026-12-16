      * ==================================================================
      * COPYBOOK : STAM045X - BALTIC MARINE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAM045X.
           05  STAM-REC-TYPE        PIC X(2).
           05  STAM-STATEMENT-NO          PIC X(12).
           05  STAM-MARINE-REF            PIC X(10).
           05  STAM-PORT-OF-LOADING       PIC X(5).
           05  STAM-UPDATED-TS            PIC X(26).
           05  STAM-SURVEYOR-REF          PIC X(12).
           05  STAM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAM-REMARKS               PIC X(120).
           05  STAM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAM-TREATY-REF            PIC X(12).
           05  STAM-PERIL-CODE            PIC X(4).
           05  STAM-FILLER          PIC X(37).
