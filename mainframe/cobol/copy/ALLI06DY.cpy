      * ==================================================================
      * COPYBOOK : ALLI06DY - AMER1INLAND ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLI06DY.
           05  ALLI-REC-TYPE        PIC X(2).
           05  ALLI-ALLOCATION-NO         PIC X(12).
           05  ALLI-INLAND-REF            PIC X(16).
           05  ALLI-SURVEYOR-REF          PIC X(12).
           05  ALLI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLI-APPROVED-FLAG         PIC X.
           05  ALLI-CANCELLED-FLAG        PIC X.
           05  ALLI-REMARKS               PIC X(120).
           05  ALLI-LINE-COUNT            PIC S9(9) COMP.
           05  ALLI-INSURED-NAME          PIC X(60).
           05  ALLI-VOYAGE-REF            PIC X(16).
           05  ALLI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ALLI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLI-FILLER          PIC X(38).
