      * ==================================================================
      * COPYBOOK : SLIL00N5 - EMEA LIABILITY SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIL00N5.
           05  SLIL-REC-TYPE        PIC X(2).
           05  SLIL-SLIP-NO               PIC X(12).
           05  SLIL-LIABILITY-REF         PIC X(10).
           05  SLIL-PORT-OF-LOADING       PIC X(5).
           05  SLIL-COUNTRY-CODE          PIC X(2).
           05  SLIL-VOYAGE-REF            PIC X(16).
           05  SLIL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIL-REMARKS               PIC X(120).
           05  SLIL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIL-LIEN-FLAG             PIC X.
           05  SLIL-SURVEYOR-REF          PIC X(12).
           05  SLIL-PERIL-CODE            PIC X(4).
           05  SLIL-CONTACT-EMAIL         PIC X(80).
           05  SLIL-CREATED-TS            PIC X(26).
           05  SLIL-FILLER          PIC X(33).
