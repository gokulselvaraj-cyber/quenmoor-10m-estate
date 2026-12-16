      * ==================================================================
      * COPYBOOK : CARL04XK - LEVANT LIABILITY CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARL04XK.
           05  CARL-REC-TYPE        PIC X(2).
           05  CARL-CARRIER-NO            PIC X(12).
           05  CARL-LIABILITY-REF         PIC X(16).
           05  CARL-TREATY-REF            PIC X(12).
           05  CARL-UPDATED-TS            PIC X(26).
           05  CARL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARL-COUNTRY-CODE          PIC X(2).
           05  CARL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARL-CANCELLED-FLAG        PIC X.
           05  CARL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARL-BROKER-REF            PIC X(14).
           05  CARL-LIEN-FLAG             PIC X.
           05  CARL-FILLER          PIC X(24).
