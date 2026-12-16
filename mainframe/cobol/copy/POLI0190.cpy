      * ==================================================================
      * COPYBOOK : POLI0190 - APAC INLAND POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLI0190.
           05  POLI-REC-TYPE        PIC X(2).
           05  POLI-POLICY-NO             PIC X(12).
           05  POLI-INLAND-REF            PIC X(12).
           05  POLI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLI-VESSEL-NAME           PIC X(40).
           05  POLI-QUANTITY              PIC S9(9) COMP.
           05  POLI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLI-STATUS-CODE           PIC X(3).
           05  POLI-CONTACT-EMAIL         PIC X(80).
           05  POLI-LINE-COUNT            PIC S9(9) COMP.
           05  POLI-PERIL-CODE            PIC X(4).
           05  POLI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLI-CREATED-TS            PIC X(26).
           05  POLI-INSURED-NAME          PIC X(60).
           05  POLI-FILLER          PIC X(28).
