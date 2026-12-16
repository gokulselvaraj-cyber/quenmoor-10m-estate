      * ==================================================================
      * COPYBOOK : VOYH06Q0 - NORDIC1HULL VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYH06Q0.
           05  VOYH-REC-TYPE        PIC X(2).
           05  VOYH-VOYAGE-NO             PIC X(12).
           05  VOYH-HULL-REF              PIC X(12).
           05  VOYH-COUNTRY-CODE          PIC X(2).
           05  VOYH-LINE-COUNT            PIC S9(9) COMP.
           05  VOYH-CANCELLED-FLAG        PIC X.
           05  VOYH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYH-UPDATED-TS            PIC X(26).
           05  VOYH-BROKER-REF            PIC X(14).
           05  VOYH-PORT-OF-LOADING       PIC X(5).
           05  VOYH-FILLER          PIC X(16).
