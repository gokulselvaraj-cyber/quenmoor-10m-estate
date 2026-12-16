      * ==================================================================
      * COPYBOOK : RECH004Z - HULL RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECH004Z.
           05  RECH-REC-TYPE        PIC X(2).
           05  RECH-RECONCILIATION-NO     PIC X(12).
           05  RECH-HULL-REF              PIC X(12).
           05  RECH-CONTACT-EMAIL         PIC X(80).
           05  RECH-QUANTITY              PIC S9(9) COMP.
           05  RECH-PERIL-CODE            PIC X(4).
           05  RECH-LIEN-FLAG             PIC X.
           05  RECH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECH-STATUS-CODE           PIC X(3).
           05  RECH-INSURED-NAME          PIC X(60).
           05  RECH-FILLER          PIC X(27).
