      * ==================================================================
      * COPYBOOK : ENDI038T - IBERIA INLAND ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDI038T.
           05  ENDI-REC-TYPE        PIC X(2).
           05  ENDI-ENDORSEMENT-NO        PIC X(12).
           05  ENDI-INLAND-REF            PIC X(12).
           05  ENDI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDI-COUNTRY-CODE          PIC X(2).
           05  ENDI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDI-BROKER-REF            PIC X(14).
           05  ENDI-TREATY-REF            PIC X(12).
           05  ENDI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDI-SURVEYOR-REF          PIC X(12).
           05  ENDI-FILLER          PIC X(21).
