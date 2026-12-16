      * ==================================================================
      * COPYBOOK : BORH07EX - IBERIA1HULL BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORH07EX.
           05  BORH-REC-TYPE        PIC X(2).
           05  BORH-BORDEREAU-NO          PIC X(12).
           05  BORH-HULL-REF              PIC X(12).
           05  BORH-CARGO-CLASS           PIC X(4).
           05  BORH-CANCELLED-FLAG        PIC X.
           05  BORH-PORT-OF-LOADING       PIC X(5).
           05  BORH-REMARKS               PIC X(120).
           05  BORH-PERIL-CODE            PIC X(4).
           05  BORH-CONTACT-EMAIL         PIC X(80).
           05  BORH-LIEN-FLAG             PIC X.
           05  BORH-SURVEYOR-REF          PIC X(12).
           05  BORH-PORT-OF-DISCHARGE     PIC X(5).
           05  BORH-FILLER          PIC X(25).
