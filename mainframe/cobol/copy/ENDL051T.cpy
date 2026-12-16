      * ==================================================================
      * COPYBOOK : ENDL051T - EMEA1LIABILITY ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDL051T.
           05  ENDL-REC-TYPE        PIC X(2).
           05  ENDL-ENDORSEMENT-NO        PIC X(12).
           05  ENDL-LIABILITY-REF         PIC X(16).
           05  ENDL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDL-VESSEL-NAME           PIC X(40).
           05  ENDL-SURVEYOR-REF          PIC X(12).
           05  ENDL-VOYAGE-REF            PIC X(16).
           05  ENDL-COUNTRY-CODE          PIC X(2).
           05  ENDL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDL-BROKER-REF            PIC X(14).
           05  ENDL-CREATED-TS            PIC X(26).
           05  ENDL-UPDATED-TS            PIC X(26).
           05  ENDL-PRIORITY              PIC S9(9) COMP.
           05  ENDL-CONTACT-EMAIL         PIC X(80).
           05  ENDL-FILLER          PIC X(33).
