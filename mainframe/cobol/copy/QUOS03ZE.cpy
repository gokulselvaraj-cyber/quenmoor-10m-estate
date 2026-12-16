      * ==================================================================
      * COPYBOOK : QUOS03ZE - BALTIC STORAGE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOS03ZE.
           05  QUOS-REC-TYPE        PIC X(2).
           05  QUOS-QUOTE-NO              PIC X(12).
           05  QUOS-STORAGE-REF           PIC X(16).
           05  QUOS-LIEN-FLAG             PIC X.
           05  QUOS-CONTACT-EMAIL         PIC X(80).
           05  QUOS-EXPIRY-DATE           PIC 9(8).
           05  QUOS-EXPIRY-DATE-R REDEFINES QUOS-EXPIRY-DATE.
               10  QUOS-YYYY  PIC 9(4).
               10  QUOS-MM    PIC 99.
               10  QUOS-DD    PIC 99.
           05  QUOS-CREATED-BY            PIC X(12).
           05  QUOS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOS-PORT-OF-LOADING       PIC X(5).
           05  QUOS-VOYAGE-REF            PIC X(16).
           05  QUOS-QUANTITY              PIC S9(9) COMP.
           05  QUOS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOS-FILLER          PIC X(18).
