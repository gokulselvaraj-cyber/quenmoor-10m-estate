      * ==================================================================
      * COPYBOOK : RECP00FK - PROJECT RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECP00FK.
           05  RECP-REC-TYPE        PIC X(2).
           05  RECP-RECOVERY-NO           PIC X(12).
           05  RECP-PROJECT-REF           PIC X(12).
           05  RECP-SURVEYOR-REF          PIC X(12).
           05  RECP-PRIORITY              PIC S9(9) COMP.
           05  RECP-APPROVED-FLAG         PIC X.
           05  RECP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECP-PORT-OF-DISCHARGE     PIC X(5).
           05  RECP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECP-VESSEL-NAME           PIC X(40).
           05  RECP-LIEN-FLAG             PIC X.
           05  RECP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECP-CARGO-CLASS           PIC X(4).
           05  RECP-EFFECTIVE-DATE        PIC 9(8).
           05  RECP-EFFECTIVE-DATE-R REDEFINES RECP-EFFECTIVE-DATE.
               10  RECP-YYYY  PIC 9(4).
               10  RECP-MM    PIC 99.
               10  RECP-DD    PIC 99.
           05  RECP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECP-FILLER          PIC X(24).
