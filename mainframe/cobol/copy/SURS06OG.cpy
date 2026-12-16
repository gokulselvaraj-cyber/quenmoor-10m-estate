      * ==================================================================
      * COPYBOOK : SURS06OG - NORDIC1STORAGE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURS06OG.
           05  SURS-REC-TYPE        PIC X(2).
           05  SURS-SURVEYOR-NO           PIC X(12).
           05  SURS-STORAGE-REF           PIC X(10).
           05  SURS-TREATY-REF            PIC X(12).
           05  SURS-APPROVED-FLAG         PIC X.
           05  SURS-STATUS-CODE           PIC X(3).
           05  SURS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURS-UPDATED-TS            PIC X(26).
           05  SURS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURS-COUNTRY-CODE          PIC X(2).
           05  SURS-PRIORITY              PIC S9(9) COMP.
           05  SURS-INSURED-NAME          PIC X(60).
           05  SURS-VESSEL-NAME           PIC X(40).
           05  SURS-VOYAGE-REF            PIC X(16).
           05  SURS-BROKER-REF            PIC X(14).
           05  SURS-FILLER          PIC X(32).
