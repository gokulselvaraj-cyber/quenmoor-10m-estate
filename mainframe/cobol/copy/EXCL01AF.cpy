      * ==================================================================
      * COPYBOOK : EXCL01AF - APAC LIABILITY EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCL01AF.
           05  EXCL-REC-TYPE        PIC X(2).
           05  EXCL-EXCESS-NO             PIC X(12).
           05  EXCL-LIABILITY-REF         PIC X(16).
           05  EXCL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCL-STATUS-CODE           PIC X(3).
           05  EXCL-SURVEYOR-REF          PIC X(12).
           05  EXCL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCL-TREATY-REF            PIC X(12).
           05  EXCL-CONTACT-EMAIL         PIC X(80).
           05  EXCL-FILLER          PIC X(31).
