      * ==================================================================
      * COPYBOOK : PORH02QQ - NORDIC HULL PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORH02QQ.
           05  PORH-REC-TYPE        PIC X(2).
           05  PORH-PORT-NO               PIC X(12).
           05  PORH-HULL-REF              PIC X(12).
           05  PORH-BROKER-REF            PIC X(14).
           05  PORH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORH-CREATED-BY            PIC X(12).
           05  PORH-SURVEYOR-REF          PIC X(12).
           05  PORH-CARGO-CLASS           PIC X(4).
           05  PORH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORH-LIEN-FLAG             PIC X.
           05  PORH-FILLER          PIC X(18).
