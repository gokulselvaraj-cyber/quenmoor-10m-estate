      * ==================================================================
      * COPYBOOK : DEPH06BL - AMER1HULL DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPH06BL.
           05  DEPH-REC-TYPE        PIC X(2).
           05  DEPH-DEPOT-NO              PIC X(12).
           05  DEPH-HULL-REF              PIC X(16).
           05  DEPH-CANCELLED-FLAG        PIC X.
           05  DEPH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPH-APPROVED-FLAG         PIC X.
           05  DEPH-PERIL-CODE            PIC X(4).
           05  DEPH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPH-CURRENCY-CODE         PIC X(3).
           05  DEPH-STATUS-CODE           PIC X(3).
           05  DEPH-PRIORITY              PIC S9(9) COMP.
           05  DEPH-SURVEYOR-REF          PIC X(12).
           05  DEPH-COUNTRY-CODE          PIC X(2).
           05  DEPH-FILLER          PIC X(25).
