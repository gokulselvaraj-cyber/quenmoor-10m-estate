      * ==================================================================
      * COPYBOOK : ENDT03FH - GULF TRANSIT ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDT03FH.
           05  ENDT-REC-TYPE        PIC X(2).
           05  ENDT-ENDORSEMENT-NO        PIC X(12).
           05  ENDT-TRANSIT-REF           PIC X(10).
           05  ENDT-LINE-COUNT            PIC S9(9) COMP.
           05  ENDT-VOYAGE-REF            PIC X(16).
           05  ENDT-PERIL-CODE            PIC X(4).
           05  ENDT-QUANTITY              PIC S9(9) COMP.
           05  ENDT-EFFECTIVE-DATE        PIC 9(8).
           05  ENDT-EFFECTIVE-DATE-R REDEFINES ENDT-EFFECTIVE-DATE.
               10  ENDT-YYYY  PIC 9(4).
               10  ENDT-MM    PIC 99.
               10  ENDT-DD    PIC 99.
           05  ENDT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDT-PRIORITY              PIC S9(9) COMP.
           05  ENDT-BROKER-REF            PIC X(14).
           05  ENDT-CONTACT-EMAIL         PIC X(80).
           05  ENDT-SETTLEMENT-DATE       PIC 9(8).
           05  ENDT-SETTLEMENT-DATE-R REDEFINES ENDT-SETTLEMENT-DATE.
               10  ENDT-YYYY  PIC 9(4).
               10  ENDT-MM    PIC 99.
               10  ENDT-DD    PIC 99.
           05  ENDT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDT-CREATED-BY            PIC X(12).
           05  ENDT-FILLER          PIC X(21).
