      * ==================================================================
      * COPYBOOK : ENDS00IH - STORAGE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDS00IH.
           05  ENDS-REC-TYPE        PIC X(2).
           05  ENDS-ENDORSEMENT-NO        PIC X(12).
           05  ENDS-STORAGE-REF           PIC X(12).
           05  ENDS-LIEN-FLAG             PIC X.
           05  ENDS-CURRENCY-CODE         PIC X(3).
           05  ENDS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDS-VESSEL-NAME           PIC X(40).
           05  ENDS-PORT-OF-LOADING       PIC X(5).
           05  ENDS-CREATED-TS            PIC X(26).
           05  ENDS-BROKER-REF            PIC X(14).
           05  ENDS-APPROVED-FLAG         PIC X.
           05  ENDS-PRIORITY              PIC S9(9) COMP.
           05  ENDS-FILLER          PIC X(33).
