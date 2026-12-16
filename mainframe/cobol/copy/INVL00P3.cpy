      * ==================================================================
      * COPYBOOK : INVL00P3 - EMEA LIABILITY INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVL00P3.
           05  INVL-REC-TYPE        PIC X(2).
           05  INVL-INVOICE-NO            PIC X(12).
           05  INVL-LIABILITY-REF         PIC X(12).
           05  INVL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVL-STATUS-CODE           PIC X(3).
           05  INVL-QUANTITY              PIC S9(9) COMP.
           05  INVL-LIEN-FLAG             PIC X.
           05  INVL-APPROVED-FLAG         PIC X.
           05  INVL-LINE-COUNT            PIC S9(9) COMP.
           05  INVL-EXPIRY-DATE           PIC 9(8).
           05  INVL-EXPIRY-DATE-R REDEFINES INVL-EXPIRY-DATE.
               10  INVL-YYYY  PIC 9(4).
               10  INVL-MM    PIC 99.
               10  INVL-DD    PIC 99.
           05  INVL-CREATED-BY            PIC X(12).
           05  INVL-PORT-OF-LOADING       PIC X(5).
           05  INVL-SURVEYOR-REF          PIC X(12).
           05  INVL-REMARKS               PIC X(120).
           05  INVL-UPDATED-TS            PIC X(26).
           05  INVL-FILLER          PIC X(31).
