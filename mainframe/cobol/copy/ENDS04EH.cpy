      * ==================================================================
      * COPYBOOK : ENDS04EH - BALTIC STORAGE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDS04EH.
           05  ENDS-REC-TYPE        PIC X(2).
           05  ENDS-ENDORSEMENT-NO        PIC X(12).
           05  ENDS-STORAGE-REF           PIC X(10).
           05  ENDS-STATUS-CODE           PIC X(3).
           05  ENDS-TREATY-REF            PIC X(12).
           05  ENDS-CARGO-CLASS           PIC X(4).
           05  ENDS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDS-COUNTRY-CODE          PIC X(2).
           05  ENDS-UPDATED-TS            PIC X(26).
           05  ENDS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDS-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDS-APPROVED-FLAG         PIC X.
           05  ENDS-FILLER          PIC X(33).
