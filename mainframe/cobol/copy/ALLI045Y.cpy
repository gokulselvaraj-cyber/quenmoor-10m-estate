      * ==================================================================
      * COPYBOOK : ALLI045Y - BALTIC INLAND ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLI045Y.
           05  ALLI-REC-TYPE        PIC X(2).
           05  ALLI-ALLOCATION-NO         PIC X(12).
           05  ALLI-INLAND-REF            PIC X(12).
           05  ALLI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ALLI-TREATY-REF            PIC X(12).
           05  ALLI-PERIL-CODE            PIC X(4).
           05  ALLI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLI-QUANTITY              PIC S9(9) COMP.
           05  ALLI-CREATED-BY            PIC X(12).
           05  ALLI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLI-FILLER          PIC X(38).
