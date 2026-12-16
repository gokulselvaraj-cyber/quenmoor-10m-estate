      * ==================================================================
      * COPYBOOK : TRES06HK - AMER1STORAGE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRES06HK.
           05  TRES-REC-TYPE        PIC X(2).
           05  TRES-TREATY-NO             PIC X(12).
           05  TRES-STORAGE-REF           PIC X(12).
           05  TRES-PRIORITY              PIC S9(9) COMP.
           05  TRES-CURRENCY-CODE         PIC X(3).
           05  TRES-STATUS-CODE           PIC X(3).
           05  TRES-CONTACT-EMAIL         PIC X(80).
           05  TRES-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TRES-REMARKS               PIC X(120).
           05  TRES-CANCELLED-FLAG        PIC X.
           05  TRES-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TRES-QUANTITY              PIC S9(9) COMP.
           05  TRES-CREATED-BY            PIC X(12).
           05  TRES-FILLER          PIC X(24).
