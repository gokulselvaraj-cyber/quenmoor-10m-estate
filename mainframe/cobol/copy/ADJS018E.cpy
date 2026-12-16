      * ==================================================================
      * COPYBOOK : ADJS018E - APAC STORAGE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJS018E.
           05  ADJS-REC-TYPE        PIC X(2).
           05  ADJS-ADJUSTER-NO           PIC X(12).
           05  ADJS-STORAGE-REF           PIC X(10).
           05  ADJS-PRIORITY              PIC S9(9) COMP.
           05  ADJS-APPROVED-FLAG         PIC X.
           05  ADJS-PERIL-CODE            PIC X(4).
           05  ADJS-TREATY-REF            PIC X(12).
           05  ADJS-CREATED-BY            PIC X(12).
           05  ADJS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJS-CONTACT-EMAIL         PIC X(80).
           05  ADJS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJS-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJS-FILLER          PIC X(30).
