      * ==================================================================
      * COPYBOOK : PORS05NQ - APAC1STORAGE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORS05NQ.
           05  PORS-REC-TYPE        PIC X(2).
           05  PORS-PORT-NO               PIC X(12).
           05  PORS-STORAGE-REF           PIC X(10).
           05  PORS-TREATY-REF            PIC X(12).
           05  PORS-COUNTRY-CODE          PIC X(2).
           05  PORS-LIEN-FLAG             PIC X.
           05  PORS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORS-VESSEL-NAME           PIC X(40).
           05  PORS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORS-QUANTITY              PIC S9(9) COMP.
           05  PORS-FILLER          PIC X(30).
