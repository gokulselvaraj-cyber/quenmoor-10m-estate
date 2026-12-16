      * ==================================================================
      * COPYBOOK : EXCT0443 - BALTIC TRANSIT EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCT0443.
           05  EXCT-REC-TYPE        PIC X(2).
           05  EXCT-EXCESS-NO             PIC X(12).
           05  EXCT-TRANSIT-REF           PIC X(10).
           05  EXCT-LIEN-FLAG             PIC X.
           05  EXCT-LINE-COUNT            PIC S9(9) COMP.
           05  EXCT-COUNTRY-CODE          PIC X(2).
           05  EXCT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCT-INSURED-NAME          PIC X(60).
           05  EXCT-VESSEL-NAME           PIC X(40).
           05  EXCT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCT-CONTACT-EMAIL         PIC X(80).
           05  EXCT-FILLER          PIC X(19).
