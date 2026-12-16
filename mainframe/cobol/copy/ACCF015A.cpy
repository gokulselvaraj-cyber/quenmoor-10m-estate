      * ==================================================================
      * COPYBOOK : ACCF015A - APAC FLEET ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCF015A.
           05  ACCF-REC-TYPE        PIC X(2).
           05  ACCF-ACCUMULATION-NO       PIC X(12).
           05  ACCF-FLEET-REF             PIC X(10).
           05  ACCF-EFFECTIVE-DATE        PIC 9(8).
           05  ACCF-EFFECTIVE-DATE-R REDEFINES ACCF-EFFECTIVE-DATE.
               10  ACCF-YYYY  PIC 9(4).
               10  ACCF-MM    PIC 99.
               10  ACCF-DD    PIC 99.
           05  ACCF-CONTACT-EMAIL         PIC X(80).
           05  ACCF-PERIL-CODE            PIC X(4).
           05  ACCF-BROKER-REF            PIC X(14).
           05  ACCF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCF-PRIORITY              PIC S9(9) COMP.
           05  ACCF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCF-CREATED-TS            PIC X(26).
           05  ACCF-VESSEL-NAME           PIC X(40).
           05  ACCF-COUNTRY-CODE          PIC X(2).
           05  ACCF-SETTLEMENT-DATE       PIC 9(8).
           05  ACCF-SETTLEMENT-DATE-R REDEFINES ACCF-SETTLEMENT-DATE.
               10  ACCF-YYYY  PIC 9(4).
               10  ACCF-MM    PIC 99.
               10  ACCF-DD    PIC 99.
           05  ACCF-CREATED-BY            PIC X(12).
           05  ACCF-FILLER          PIC X(38).
