      * ==================================================================
      * COPYBOOK : CESS024J - AMER STORAGE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESS024J.
           05  CESS-REC-TYPE        PIC X(2).
           05  CESS-CESSION-NO            PIC X(12).
           05  CESS-STORAGE-REF           PIC X(16).
           05  CESS-EXPIRY-DATE           PIC 9(8).
           05  CESS-EXPIRY-DATE-R REDEFINES CESS-EXPIRY-DATE.
               10  CESS-YYYY  PIC 9(4).
               10  CESS-MM    PIC 99.
               10  CESS-DD    PIC 99.
           05  CESS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESS-LIEN-FLAG             PIC X.
           05  CESS-PORT-OF-DISCHARGE     PIC X(5).
           05  CESS-QUANTITY              PIC S9(9) COMP.
           05  CESS-CREATED-BY            PIC X(12).
           05  CESS-SURVEYOR-REF          PIC X(12).
           05  CESS-VESSEL-NAME           PIC X(40).
           05  CESS-FILLER          PIC X(35).
