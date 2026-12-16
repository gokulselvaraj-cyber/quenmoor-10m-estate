      * ==================================================================
      * COPYBOOK : MANI00QZ - EMEA INLAND MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANI00QZ.
           05  MANI-REC-TYPE        PIC X(2).
           05  MANI-MANIFEST-NO           PIC X(12).
           05  MANI-INLAND-REF            PIC X(10).
           05  MANI-PORT-OF-LOADING       PIC X(5).
           05  MANI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANI-CREATED-TS            PIC X(26).
           05  MANI-INSURED-NAME          PIC X(60).
           05  MANI-CANCELLED-FLAG        PIC X.
           05  MANI-REMARKS               PIC X(120).
           05  MANI-LIEN-FLAG             PIC X.
           05  MANI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANI-TREATY-REF            PIC X(12).
           05  MANI-BROKER-REF            PIC X(14).
           05  MANI-CARGO-CLASS           PIC X(4).
           05  MANI-FILLER          PIC X(27).
