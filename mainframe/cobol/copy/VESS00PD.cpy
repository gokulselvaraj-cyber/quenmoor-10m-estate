      * ==================================================================
      * COPYBOOK : VESS00PD - EMEA STORAGE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESS00PD.
           05  VESS-REC-TYPE        PIC X(2).
           05  VESS-VESSEL-NO             PIC X(12).
           05  VESS-STORAGE-REF           PIC X(10).
           05  VESS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESS-CREATED-BY            PIC X(12).
           05  VESS-PERIL-CODE            PIC X(4).
           05  VESS-CURRENCY-CODE         PIC X(3).
           05  VESS-QUANTITY              PIC S9(9) COMP.
           05  VESS-CREATED-TS            PIC X(26).
           05  VESS-STATUS-CODE           PIC X(3).
           05  VESS-EXPIRY-DATE           PIC 9(8).
           05  VESS-EXPIRY-DATE-R REDEFINES VESS-EXPIRY-DATE.
               10  VESS-YYYY  PIC 9(4).
               10  VESS-MM    PIC 99.
               10  VESS-DD    PIC 99.
           05  VESS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESS-FILLER          PIC X(17).
