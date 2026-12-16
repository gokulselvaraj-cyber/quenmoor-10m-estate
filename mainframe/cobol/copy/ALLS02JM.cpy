      * ==================================================================
      * COPYBOOK : ALLS02JM - NORDIC STORAGE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLS02JM.
           05  ALLS-REC-TYPE        PIC X(2).
           05  ALLS-ALLOCATION-NO         PIC X(12).
           05  ALLS-STORAGE-REF           PIC X(16).
           05  ALLS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLS-CARGO-CLASS           PIC X(4).
           05  ALLS-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLS-VOYAGE-REF            PIC X(16).
           05  ALLS-TREATY-REF            PIC X(12).
           05  ALLS-CANCELLED-FLAG        PIC X.
           05  ALLS-BROKER-REF            PIC X(14).
           05  ALLS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLS-FILLER          PIC X(26).
