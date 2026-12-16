      * ==================================================================
      * COPYBOOK : MANL083Z - GULF1LIABILITY MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANL083Z.
           05  MANL-REC-TYPE        PIC X(2).
           05  MANL-MANIFEST-NO           PIC X(12).
           05  MANL-LIABILITY-REF         PIC X(10).
           05  MANL-STATUS-CODE           PIC X(3).
           05  MANL-VESSEL-NAME           PIC X(40).
           05  MANL-PRIORITY              PIC S9(9) COMP.
           05  MANL-COUNTRY-CODE          PIC X(2).
           05  MANL-PERIL-CODE            PIC X(4).
           05  MANL-REMARKS               PIC X(120).
           05  MANL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANL-APPROVED-FLAG         PIC X.
           05  MANL-FILLER          PIC X(39).
