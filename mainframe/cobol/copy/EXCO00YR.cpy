      * ==================================================================
      * COPYBOOK : EXCO00YR - EMEA OFFSHORE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCO00YR.
           05  EXCO-REC-TYPE        PIC X(2).
           05  EXCO-EXCESS-NO             PIC X(12).
           05  EXCO-OFFSHORE-REF          PIC X(12).
           05  EXCO-REMARKS               PIC X(120).
           05  EXCO-CONTACT-EMAIL         PIC X(80).
           05  EXCO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCO-COUNTRY-CODE          PIC X(2).
           05  EXCO-LIEN-FLAG             PIC X.
           05  EXCO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCO-LINE-COUNT            PIC S9(9) COMP.
           05  EXCO-TREATY-REF            PIC X(12).
           05  EXCO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCO-FILLER          PIC X(19).
