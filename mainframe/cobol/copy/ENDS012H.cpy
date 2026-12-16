      * ==================================================================
      * COPYBOOK : ENDS012H - EMEA STORAGE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDS012H.
           05  ENDS-REC-TYPE        PIC X(2).
           05  ENDS-ENDORSEMENT-NO        PIC X(12).
           05  ENDS-STORAGE-REF           PIC X(16).
           05  ENDS-CARGO-CLASS           PIC X(4).
           05  ENDS-CREATED-TS            PIC X(26).
           05  ENDS-VOYAGE-REF            PIC X(16).
           05  ENDS-LIEN-FLAG             PIC X.
           05  ENDS-APPROVED-FLAG         PIC X.
           05  ENDS-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDS-VESSEL-NAME           PIC X(40).
           05  ENDS-QUANTITY              PIC S9(9) COMP.
           05  ENDS-UPDATED-TS            PIC X(26).
           05  ENDS-TREATY-REF            PIC X(12).
           05  ENDS-FILLER          PIC X(33).
