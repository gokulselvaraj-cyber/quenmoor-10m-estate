      * ==================================================================
      * COPYBOOK : ACCF079A - IBERIA1FLEET ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCF079A.
           05  ACCF-REC-TYPE        PIC X(2).
           05  ACCF-ACCUMULATION-NO       PIC X(12).
           05  ACCF-FLEET-REF             PIC X(12).
           05  ACCF-PRIORITY              PIC S9(9) COMP.
           05  ACCF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCF-CREATED-BY            PIC X(12).
           05  ACCF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCF-SURVEYOR-REF          PIC X(12).
           05  ACCF-EFFECTIVE-DATE        PIC 9(8).
           05  ACCF-EFFECTIVE-DATE-R REDEFINES ACCF-EFFECTIVE-DATE.
               10  ACCF-YYYY  PIC 9(4).
               10  ACCF-MM    PIC 99.
               10  ACCF-DD    PIC 99.
           05  ACCF-INSURED-NAME          PIC X(60).
           05  ACCF-LIEN-FLAG             PIC X.
           05  ACCF-CONTACT-EMAIL         PIC X(80).
           05  ACCF-FILLER          PIC X(38).
