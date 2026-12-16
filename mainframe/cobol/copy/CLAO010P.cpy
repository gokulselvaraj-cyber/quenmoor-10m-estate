      * ==================================================================
      * COPYBOOK : CLAO010P - EMEA OFFSHORE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAO010P.
           05  CLAO-REC-TYPE        PIC X(2).
           05  CLAO-CLAIM-NO              PIC X(12).
           05  CLAO-OFFSHORE-REF          PIC X(12).
           05  CLAO-PRIORITY              PIC S9(9) COMP.
           05  CLAO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAO-CREATED-TS            PIC X(26).
           05  CLAO-LIEN-FLAG             PIC X.
           05  CLAO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAO-VOYAGE-REF            PIC X(16).
           05  CLAO-CONTACT-EMAIL         PIC X(80).
           05  CLAO-UPDATED-TS            PIC X(26).
           05  CLAO-FILLER          PIC X(17).
