      * ==================================================================
      * COPYBOOK : CESB07CV - IBERIA1BROKER CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESB07CV.
           05  CESB-REC-TYPE        PIC X(2).
           05  CESB-CESSION-NO            PIC X(12).
           05  CESB-BROKER-REF            PIC X(10).
           05  CESB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESB-QUANTITY              PIC S9(9) COMP.
           05  CESB-PRIORITY              PIC S9(9) COMP.
           05  CESB-CONTACT-EMAIL         PIC X(80).
           05  CESB-CREATED-BY            PIC X(12).
           05  CESB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESB-SURVEYOR-REF          PIC X(12).
           05  CESB-EFFECTIVE-DATE        PIC 9(8).
           05  CESB-EFFECTIVE-DATE-R REDEFINES CESB-EFFECTIVE-DATE.
               10  CESB-YYYY  PIC 9(4).
               10  CESB-MM    PIC 99.
               10  CESB-DD    PIC 99.
           05  CESB-FILLER          PIC X(23).
