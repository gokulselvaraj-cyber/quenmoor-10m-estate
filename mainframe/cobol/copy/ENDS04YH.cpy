      * ==================================================================
      * COPYBOOK : ENDS04YH - LEVANT STORAGE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDS04YH.
           05  ENDS-REC-TYPE        PIC X(2).
           05  ENDS-ENDORSEMENT-NO        PIC X(12).
           05  ENDS-STORAGE-REF           PIC X(16).
           05  ENDS-VOYAGE-REF            PIC X(16).
           05  ENDS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDS-PRIORITY              PIC S9(9) COMP.
           05  ENDS-CANCELLED-FLAG        PIC X.
           05  ENDS-CREATED-TS            PIC X(26).
           05  ENDS-TREATY-REF            PIC X(12).
           05  ENDS-PORT-OF-LOADING       PIC X(5).
           05  ENDS-VESSEL-NAME           PIC X(40).
           05  ENDS-LINE-COUNT            PIC S9(9) COMP.
           05  ENDS-LIEN-FLAG             PIC X.
           05  ENDS-COUNTRY-CODE          PIC X(2).
           05  ENDS-FILLER          PIC X(33).
