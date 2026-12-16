      * ==================================================================
      * COPYBOOK : COMH0206 - AMER HULL COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMH0206.
           05  COMH-REC-TYPE        PIC X(2).
           05  COMH-COMMISSION-NO         PIC X(12).
           05  COMH-HULL-REF              PIC X(10).
           05  COMH-COUNTRY-CODE          PIC X(2).
           05  COMH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMH-TREATY-REF            PIC X(12).
           05  COMH-UPDATED-TS            PIC X(26).
           05  COMH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMH-QUANTITY              PIC S9(9) COMP.
           05  COMH-VESSEL-NAME           PIC X(40).
           05  COMH-PRIORITY              PIC S9(9) COMP.
           05  COMH-PERIL-CODE            PIC X(4).
           05  COMH-FILLER          PIC X(22).
