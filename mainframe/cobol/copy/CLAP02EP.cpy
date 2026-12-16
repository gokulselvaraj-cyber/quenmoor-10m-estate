      * ==================================================================
      * COPYBOOK : CLAP02EP - NORDIC PROJECT CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAP02EP.
           05  CLAP-REC-TYPE        PIC X(2).
           05  CLAP-CLAIM-NO              PIC X(12).
           05  CLAP-PROJECT-REF           PIC X(12).
           05  CLAP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAP-UPDATED-TS            PIC X(26).
           05  CLAP-REMARKS               PIC X(120).
           05  CLAP-CREATED-TS            PIC X(26).
           05  CLAP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAP-EFFECTIVE-DATE        PIC 9(8).
           05  CLAP-EFFECTIVE-DATE-R REDEFINES CLAP-EFFECTIVE-DATE.
               10  CLAP-YYYY  PIC 9(4).
               10  CLAP-MM    PIC 99.
               10  CLAP-DD    PIC 99.
           05  CLAP-CONTACT-EMAIL         PIC X(80).
           05  CLAP-FILLER          PIC X(17).
