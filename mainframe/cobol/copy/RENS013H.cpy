      * ==================================================================
      * COPYBOOK : RENS013H - EMEA STORAGE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENS013H.
           05  RENS-REC-TYPE        PIC X(2).
           05  RENS-RENEWAL-NO            PIC X(12).
           05  RENS-STORAGE-REF           PIC X(16).
           05  RENS-APPROVED-FLAG         PIC X.
           05  RENS-SURVEYOR-REF          PIC X(12).
           05  RENS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENS-CANCELLED-FLAG        PIC X.
           05  RENS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENS-CARGO-CLASS           PIC X(4).
           05  RENS-CONTACT-EMAIL         PIC X(80).
           05  RENS-PORT-OF-LOADING       PIC X(5).
           05  RENS-VOYAGE-REF            PIC X(16).
           05  RENS-SETTLEMENT-DATE       PIC 9(8).
           05  RENS-SETTLEMENT-DATE-R REDEFINES RENS-SETTLEMENT-DATE.
               10  RENS-YYYY  PIC 9(4).
               10  RENS-MM    PIC 99.
               10  RENS-DD    PIC 99.
           05  RENS-BROKER-REF            PIC X(14).
           05  RENS-FILLER          PIC X(21).
