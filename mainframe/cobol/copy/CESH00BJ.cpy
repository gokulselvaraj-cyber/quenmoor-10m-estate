      * ==================================================================
      * COPYBOOK : CESH00BJ - HULL CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESH00BJ.
           05  CESH-REC-TYPE        PIC X(2).
           05  CESH-CESSION-NO            PIC X(12).
           05  CESH-HULL-REF              PIC X(16).
           05  CESH-REMARKS               PIC X(120).
           05  CESH-PERIL-CODE            PIC X(4).
           05  CESH-APPROVED-FLAG         PIC X.
           05  CESH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESH-CANCELLED-FLAG        PIC X.
           05  CESH-PRIORITY              PIC S9(9) COMP.
           05  CESH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESH-FILLER          PIC X(23).
