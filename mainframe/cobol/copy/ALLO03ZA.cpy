      * ==================================================================
      * COPYBOOK : ALLO03ZA - BALTIC OFFSHORE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLO03ZA.
           05  ALLO-REC-TYPE        PIC X(2).
           05  ALLO-ALLOCATION-NO         PIC X(12).
           05  ALLO-OFFSHORE-REF          PIC X(16).
           05  ALLO-LINE-COUNT            PIC S9(9) COMP.
           05  ALLO-TREATY-REF            PIC X(12).
           05  ALLO-APPROVED-FLAG         PIC X.
           05  ALLO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLO-PRIORITY              PIC S9(9) COMP.
           05  ALLO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ALLO-LIEN-FLAG             PIC X.
           05  ALLO-SURVEYOR-REF          PIC X(12).
           05  ALLO-CARGO-CLASS           PIC X(4).
           05  ALLO-FILLER          PIC X(38).
