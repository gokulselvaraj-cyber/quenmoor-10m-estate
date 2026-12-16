      * ==================================================================
      * COPYBOOK : MANI01AZ - APAC INLAND MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANI01AZ.
           05  MANI-REC-TYPE        PIC X(2).
           05  MANI-MANIFEST-NO           PIC X(12).
           05  MANI-INLAND-REF            PIC X(12).
           05  MANI-TREATY-REF            PIC X(12).
           05  MANI-STATUS-CODE           PIC X(3).
           05  MANI-BROKER-REF            PIC X(14).
           05  MANI-SURVEYOR-REF          PIC X(12).
           05  MANI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANI-QUANTITY              PIC S9(9) COMP.
           05  MANI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANI-FILLER          PIC X(27).
