      * ==================================================================
      * COPYBOOK : DEDB053J - EMEA1BROKER DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDB053J.
           05  DEDB-REC-TYPE        PIC X(2).
           05  DEDB-DEDUCTIBLE-NO         PIC X(12).
           05  DEDB-BROKER-REF            PIC X(12).
           05  DEDB-INSURED-NAME          PIC X(60).
           05  DEDB-LIEN-FLAG             PIC X.
           05  DEDB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDB-CREATED-TS            PIC X(26).
           05  DEDB-CANCELLED-FLAG        PIC X.
           05  DEDB-CONTACT-EMAIL         PIC X(80).
           05  DEDB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDB-STATUS-CODE           PIC X(3).
           05  DEDB-EFFECTIVE-DATE        PIC 9(8).
           05  DEDB-EFFECTIVE-DATE-R REDEFINES DEDB-EFFECTIVE-DATE.
               10  DEDB-YYYY  PIC 9(4).
               10  DEDB-MM    PIC 99.
               10  DEDB-DD    PIC 99.
           05  DEDB-PRIORITY              PIC S9(9) COMP.
           05  DEDB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDB-FILLER          PIC X(23).
