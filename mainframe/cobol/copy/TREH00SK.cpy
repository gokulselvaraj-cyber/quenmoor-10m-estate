      * ==================================================================
      * COPYBOOK : TREH00SK - EMEA HULL TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREH00SK.
           05  TREH-REC-TYPE        PIC X(2).
           05  TREH-TREATY-NO             PIC X(12).
           05  TREH-HULL-REF              PIC X(16).
           05  TREH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREH-LINE-COUNT            PIC S9(9) COMP.
           05  TREH-CONTACT-EMAIL         PIC X(80).
           05  TREH-PRIORITY              PIC S9(9) COMP.
           05  TREH-CREATED-TS            PIC X(26).
           05  TREH-LIEN-FLAG             PIC X.
           05  TREH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREH-SURVEYOR-REF          PIC X(12).
           05  TREH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREH-FILLER          PIC X(36).
