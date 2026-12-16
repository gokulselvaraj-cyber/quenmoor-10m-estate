      * ==================================================================
      * COPYBOOK : TRES085K - GULF1STORAGE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRES085K.
           05  TRES-REC-TYPE        PIC X(2).
           05  TRES-TREATY-NO             PIC X(12).
           05  TRES-STORAGE-REF           PIC X(16).
           05  TRES-VESSEL-NAME           PIC X(40).
           05  TRES-LINE-COUNT            PIC S9(9) COMP.
           05  TRES-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TRES-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TRES-VOYAGE-REF            PIC X(16).
           05  TRES-PERIL-CODE            PIC X(4).
           05  TRES-REMARKS               PIC X(120).
           05  TRES-CARGO-CLASS           PIC X(4).
           05  TRES-FILLER          PIC X(24).
