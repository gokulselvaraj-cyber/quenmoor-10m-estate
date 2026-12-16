      * ==================================================================
      * COPYBOOK : CLAP06UP - NORDIC1PROJECT CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAP06UP.
           05  CLAP-REC-TYPE        PIC X(2).
           05  CLAP-CLAIM-NO              PIC X(12).
           05  CLAP-PROJECT-REF           PIC X(16).
           05  CLAP-PERIL-CODE            PIC X(4).
           05  CLAP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAP-PORT-OF-LOADING       PIC X(5).
           05  CLAP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAP-PRIORITY              PIC S9(9) COMP.
           05  CLAP-CREATED-TS            PIC X(26).
           05  CLAP-CONTACT-EMAIL         PIC X(80).
           05  CLAP-BROKER-REF            PIC X(14).
           05  CLAP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAP-VOYAGE-REF            PIC X(16).
           05  CLAP-FILLER          PIC X(17).
