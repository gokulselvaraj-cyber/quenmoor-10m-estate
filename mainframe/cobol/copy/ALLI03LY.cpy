      * ==================================================================
      * COPYBOOK : ALLI03LY - GULF INLAND ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLI03LY.
           05  ALLI-REC-TYPE        PIC X(2).
           05  ALLI-ALLOCATION-NO         PIC X(12).
           05  ALLI-INLAND-REF            PIC X(16).
           05  ALLI-COUNTRY-CODE          PIC X(2).
           05  ALLI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLI-PERIL-CODE            PIC X(4).
           05  ALLI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLI-SURVEYOR-REF          PIC X(12).
           05  ALLI-PRIORITY              PIC S9(9) COMP.
           05  ALLI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLI-INSURED-NAME          PIC X(60).
           05  ALLI-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLI-FILLER          PIC X(38).
