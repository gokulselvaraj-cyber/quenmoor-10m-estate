      * ==================================================================
      * COPYBOOK : VESL06WP - NORDIC1LIABILITY VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESL06WP.
           05  VESL-REC-TYPE        PIC X(2).
           05  VESL-VESSEL-NO             PIC X(12).
           05  VESL-LIABILITY-REF         PIC X(10).
           05  VESL-QUANTITY              PIC S9(9) COMP.
           05  VESL-LIEN-FLAG             PIC X.
           05  VESL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESL-VOYAGE-REF            PIC X(16).
           05  VESL-UPDATED-TS            PIC X(26).
           05  VESL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESL-CREATED-TS            PIC X(26).
           05  VESL-CARGO-CLASS           PIC X(4).
           05  VESL-APPROVED-FLAG         PIC X.
           05  VESL-FILLER          PIC X(17).
