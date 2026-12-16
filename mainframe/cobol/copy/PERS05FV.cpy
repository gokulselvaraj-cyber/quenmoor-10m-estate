      * ==================================================================
      * COPYBOOK : PERS05FV - EMEA1STORAGE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERS05FV.
           05  PERS-REC-TYPE        PIC X(2).
           05  PERS-PERIL-NO              PIC X(12).
           05  PERS-STORAGE-REF           PIC X(16).
           05  PERS-LINE-COUNT            PIC S9(9) COMP.
           05  PERS-VOYAGE-REF            PIC X(16).
           05  PERS-PORT-OF-LOADING       PIC X(5).
           05  PERS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERS-CONTACT-EMAIL         PIC X(80).
           05  PERS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERS-CREATED-BY            PIC X(12).
           05  PERS-LIEN-FLAG             PIC X.
           05  PERS-STATUS-CODE           PIC X(3).
           05  PERS-COUNTRY-CODE          PIC X(2).
           05  PERS-FILLER          PIC X(35).
