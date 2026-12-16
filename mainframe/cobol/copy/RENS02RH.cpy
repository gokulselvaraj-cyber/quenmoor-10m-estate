      * ==================================================================
      * COPYBOOK : RENS02RH - NORDIC STORAGE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENS02RH.
           05  RENS-REC-TYPE        PIC X(2).
           05  RENS-RENEWAL-NO            PIC X(12).
           05  RENS-STORAGE-REF           PIC X(10).
           05  RENS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENS-CONTACT-EMAIL         PIC X(80).
           05  RENS-INSURED-NAME          PIC X(60).
           05  RENS-SETTLEMENT-DATE       PIC 9(8).
           05  RENS-SETTLEMENT-DATE-R REDEFINES RENS-SETTLEMENT-DATE.
               10  RENS-YYYY  PIC 9(4).
               10  RENS-MM    PIC 99.
               10  RENS-DD    PIC 99.
           05  RENS-EXPIRY-DATE           PIC 9(8).
           05  RENS-EXPIRY-DATE-R REDEFINES RENS-EXPIRY-DATE.
               10  RENS-YYYY  PIC 9(4).
               10  RENS-MM    PIC 99.
               10  RENS-DD    PIC 99.
           05  RENS-SURVEYOR-REF          PIC X(12).
           05  RENS-LIEN-FLAG             PIC X.
           05  RENS-UPDATED-TS            PIC X(26).
           05  RENS-VOYAGE-REF            PIC X(16).
           05  RENS-CANCELLED-FLAG        PIC X.
           05  RENS-FILLER          PIC X(21).
