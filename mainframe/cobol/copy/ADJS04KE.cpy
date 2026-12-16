      * ==================================================================
      * COPYBOOK : ADJS04KE - LEVANT STORAGE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJS04KE.
           05  ADJS-REC-TYPE        PIC X(2).
           05  ADJS-ADJUSTER-NO           PIC X(12).
           05  ADJS-STORAGE-REF           PIC X(10).
           05  ADJS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ADJS-STATUS-CODE           PIC X(3).
           05  ADJS-SURVEYOR-REF          PIC X(12).
           05  ADJS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJS-PORT-OF-LOADING       PIC X(5).
           05  ADJS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJS-CREATED-TS            PIC X(26).
           05  ADJS-FILLER          PIC X(30).
