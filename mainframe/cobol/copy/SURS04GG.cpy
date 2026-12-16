      * ==================================================================
      * COPYBOOK : SURS04GG - LEVANT STORAGE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURS04GG.
           05  SURS-REC-TYPE        PIC X(2).
           05  SURS-SURVEYOR-NO           PIC X(12).
           05  SURS-STORAGE-REF           PIC X(10).
           05  SURS-PRIORITY              PIC S9(9) COMP.
           05  SURS-STATUS-CODE           PIC X(3).
           05  SURS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURS-SURVEYOR-REF          PIC X(12).
           05  SURS-LIEN-FLAG             PIC X.
           05  SURS-TREATY-REF            PIC X(12).
           05  SURS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURS-FILLER          PIC X(32).
