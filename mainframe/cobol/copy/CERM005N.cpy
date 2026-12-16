      * ==================================================================
      * COPYBOOK : CERM005N - MARINE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERM005N.
           05  CERM-REC-TYPE        PIC X(2).
           05  CERM-CERTIFICATE-NO        PIC X(12).
           05  CERM-MARINE-REF            PIC X(10).
           05  CERM-REMARKS               PIC X(120).
           05  CERM-EXPIRY-DATE           PIC 9(8).
           05  CERM-EXPIRY-DATE-R REDEFINES CERM-EXPIRY-DATE.
               10  CERM-YYYY  PIC 9(4).
               10  CERM-MM    PIC 99.
               10  CERM-DD    PIC 99.
           05  CERM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERM-LIEN-FLAG             PIC X.
           05  CERM-SURVEYOR-REF          PIC X(12).
           05  CERM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERM-INSURED-NAME          PIC X(60).
           05  CERM-SETTLEMENT-DATE       PIC 9(8).
           05  CERM-SETTLEMENT-DATE-R REDEFINES CERM-SETTLEMENT-DATE.
               10  CERM-YYYY  PIC 9(4).
               10  CERM-MM    PIC 99.
               10  CERM-DD    PIC 99.
           05  CERM-FILLER          PIC X(27).
