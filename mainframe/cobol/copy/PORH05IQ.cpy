      * ==================================================================
      * COPYBOOK : PORH05IQ - EMEA1HULL PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORH05IQ.
           05  PORH-REC-TYPE        PIC X(2).
           05  PORH-PORT-NO               PIC X(12).
           05  PORH-HULL-REF              PIC X(16).
           05  PORH-CANCELLED-FLAG        PIC X.
           05  PORH-STATUS-CODE           PIC X(3).
           05  PORH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORH-LIEN-FLAG             PIC X.
           05  PORH-PRIORITY              PIC S9(9) COMP.
           05  PORH-CONTACT-EMAIL         PIC X(80).
           05  PORH-CREATED-BY            PIC X(12).
           05  PORH-FILLER          PIC X(18).
