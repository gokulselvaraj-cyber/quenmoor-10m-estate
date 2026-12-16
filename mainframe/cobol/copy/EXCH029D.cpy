      * ==================================================================
      * COPYBOOK : EXCH029D - NORDIC HULL EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH029D.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCLUSION-NO          PIC X(12).
           05  EXCH-HULL-REF              PIC X(16).
           05  EXCH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCH-LIEN-FLAG             PIC X.
           05  EXCH-UPDATED-TS            PIC X(26).
           05  EXCH-VESSEL-NAME           PIC X(40).
           05  EXCH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCH-BROKER-REF            PIC X(14).
           05  EXCH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCH-STATUS-CODE           PIC X(3).
           05  EXCH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCH-CONTACT-EMAIL         PIC X(80).
           05  EXCH-PORT-OF-LOADING       PIC X(5).
           05  EXCH-FILLER          PIC X(17).
