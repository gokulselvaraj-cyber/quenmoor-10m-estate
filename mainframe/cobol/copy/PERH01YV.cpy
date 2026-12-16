      * ==================================================================
      * COPYBOOK : PERH01YV - AMER HULL PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERH01YV.
           05  PERH-REC-TYPE        PIC X(2).
           05  PERH-PERIL-NO              PIC X(12).
           05  PERH-HULL-REF              PIC X(16).
           05  PERH-TREATY-REF            PIC X(12).
           05  PERH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERH-REMARKS               PIC X(120).
           05  PERH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERH-PRIORITY              PIC S9(9) COMP.
           05  PERH-PERIL-CODE            PIC X(4).
           05  PERH-FILLER          PIC X(23).
