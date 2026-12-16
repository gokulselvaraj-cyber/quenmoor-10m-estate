      * ==================================================================
      * COPYBOOK : CESS038J - IBERIA STORAGE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESS038J.
           05  CESS-REC-TYPE        PIC X(2).
           05  CESS-CESSION-NO            PIC X(12).
           05  CESS-STORAGE-REF           PIC X(16).
           05  CESS-LIEN-FLAG             PIC X.
           05  CESS-PORT-OF-LOADING       PIC X(5).
           05  CESS-PORT-OF-DISCHARGE     PIC X(5).
           05  CESS-INSURED-NAME          PIC X(60).
           05  CESS-TREATY-REF            PIC X(12).
           05  CESS-CREATED-BY            PIC X(12).
           05  CESS-COUNTRY-CODE          PIC X(2).
           05  CESS-BROKER-REF            PIC X(14).
           05  CESS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESS-STATUS-CODE           PIC X(3).
           05  CESS-SETTLEMENT-DATE       PIC 9(8).
           05  CESS-SETTLEMENT-DATE-R REDEFINES CESS-SETTLEMENT-DATE.
               10  CESS-YYYY  PIC 9(4).
               10  CESS-MM    PIC 99.
               10  CESS-DD    PIC 99.
           05  CESS-PRIORITY              PIC S9(9) COMP.
           05  CESS-FILLER          PIC X(35).
