      * ==================================================================
      * COPYBOOK : CLAP01UP - AMER PROJECT CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAP01UP.
           05  CLAP-REC-TYPE        PIC X(2).
           05  CLAP-CLAIM-NO              PIC X(12).
           05  CLAP-PROJECT-REF           PIC X(16).
           05  CLAP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAP-CREATED-BY            PIC X(12).
           05  CLAP-BROKER-REF            PIC X(14).
           05  CLAP-COUNTRY-CODE          PIC X(2).
           05  CLAP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAP-CURRENCY-CODE         PIC X(3).
           05  CLAP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAP-SURVEYOR-REF          PIC X(12).
           05  CLAP-TREATY-REF            PIC X(12).
           05  CLAP-PRIORITY              PIC S9(9) COMP.
           05  CLAP-FILLER          PIC X(17).
