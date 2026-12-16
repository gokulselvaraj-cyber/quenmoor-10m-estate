      * ==================================================================
      * COPYBOOK : STAM02HX - NORDIC MARINE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAM02HX.
           05  STAM-REC-TYPE        PIC X(2).
           05  STAM-STATEMENT-NO          PIC X(12).
           05  STAM-MARINE-REF            PIC X(10).
           05  STAM-CONTACT-EMAIL         PIC X(80).
           05  STAM-STATUS-CODE           PIC X(3).
           05  STAM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAM-VESSEL-NAME           PIC X(40).
           05  STAM-PERIL-CODE            PIC X(4).
           05  STAM-TREATY-REF            PIC X(12).
           05  STAM-UPDATED-TS            PIC X(26).
           05  STAM-QUANTITY              PIC S9(9) COMP.
           05  STAM-FILLER          PIC X(37).
