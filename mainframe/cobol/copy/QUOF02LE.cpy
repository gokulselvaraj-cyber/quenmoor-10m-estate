      * ==================================================================
      * COPYBOOK : QUOF02LE - NORDIC FLEET QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOF02LE.
           05  QUOF-REC-TYPE        PIC X(2).
           05  QUOF-QUOTE-NO              PIC X(12).
           05  QUOF-FLEET-REF             PIC X(16).
           05  QUOF-STATUS-CODE           PIC X(3).
           05  QUOF-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOF-CREATED-BY            PIC X(12).
           05  QUOF-CANCELLED-FLAG        PIC X.
           05  QUOF-BROKER-REF            PIC X(14).
           05  QUOF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOF-COUNTRY-CODE          PIC X(2).
           05  QUOF-FILLER          PIC X(18).
