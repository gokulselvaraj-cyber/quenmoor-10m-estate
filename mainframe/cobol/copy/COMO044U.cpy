      * ==================================================================
      * COPYBOOK : COMO044U - BALTIC OFFSHORE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMO044U.
           05  COMO-REC-TYPE        PIC X(2).
           05  COMO-COMMISSION-NO         PIC X(12).
           05  COMO-OFFSHORE-REF          PIC X(10).
           05  COMO-CREATED-BY            PIC X(12).
           05  COMO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMO-STATUS-CODE           PIC X(3).
           05  COMO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMO-PRIORITY              PIC S9(9) COMP.
           05  COMO-PORT-OF-DISCHARGE     PIC X(5).
           05  COMO-CONTACT-EMAIL         PIC X(80).
           05  COMO-REMARKS               PIC X(120).
           05  COMO-PORT-OF-LOADING       PIC X(5).
           05  COMO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMO-FILLER          PIC X(22).
