      * ==================================================================
      * COPYBOOK : CESI04AV - BALTIC INLAND CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESI04AV.
           05  CESI-REC-TYPE        PIC X(2).
           05  CESI-CESSION-NO            PIC X(12).
           05  CESI-INLAND-REF            PIC X(12).
           05  CESI-APPROVED-FLAG         PIC X.
           05  CESI-CONTACT-EMAIL         PIC X(80).
           05  CESI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESI-VOYAGE-REF            PIC X(16).
           05  CESI-PRIORITY              PIC S9(9) COMP.
           05  CESI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESI-COUNTRY-CODE          PIC X(2).
           05  CESI-FILLER          PIC X(23).
