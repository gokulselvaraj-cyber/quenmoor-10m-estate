      * ==================================================================
      * COPYBOOK : COMH05C6 - EMEA1HULL COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMH05C6.
           05  COMH-REC-TYPE        PIC X(2).
           05  COMH-COMMISSION-NO         PIC X(12).
           05  COMH-HULL-REF              PIC X(12).
           05  COMH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMH-REMARKS               PIC X(120).
           05  COMH-TREATY-REF            PIC X(12).
           05  COMH-CURRENCY-CODE         PIC X(3).
           05  COMH-VOYAGE-REF            PIC X(16).
           05  COMH-PORT-OF-LOADING       PIC X(5).
           05  COMH-APPROVED-FLAG         PIC X.
           05  COMH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMH-CANCELLED-FLAG        PIC X.
           05  COMH-FILLER          PIC X(22).
