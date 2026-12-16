      * ==================================================================
      * COPYBOOK : INSI064F - AMER1INLAND INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI064F.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSURED-NO            PIC X(12).
           05  INSI-INLAND-REF            PIC X(10).
           05  INSI-STATUS-CODE           PIC X(3).
           05  INSI-CREATED-TS            PIC X(26).
           05  INSI-VESSEL-NAME           PIC X(40).
           05  INSI-LIEN-FLAG             PIC X.
           05  INSI-QUANTITY              PIC S9(9) COMP.
           05  INSI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSI-CONTACT-EMAIL         PIC X(80).
           05  INSI-EFFECTIVE-DATE        PIC 9(8).
           05  INSI-EFFECTIVE-DATE-R REDEFINES INSI-EFFECTIVE-DATE.
               10  INSI-YYYY  PIC 9(4).
               10  INSI-MM    PIC 99.
               10  INSI-DD    PIC 99.
           05  INSI-INSURED-NAME          PIC X(60).
           05  INSI-VOYAGE-REF            PIC X(16).
           05  INSI-FILLER          PIC X(31).
