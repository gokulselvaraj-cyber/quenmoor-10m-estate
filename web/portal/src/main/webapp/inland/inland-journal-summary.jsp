<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-journal-summary: inland journal before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Journal" />
</jsp:include>
<div class="qnm-page qnm-inland-journal">
  <h1>Inland Journal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Journal no</th>
      <th>Inland ref</th>
      <th>Effective date</th>
      <th>Surveyor ref</th>
      <th>Cargo class</th>
      <th>Net amount</th>
      <th>Expiry date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandJournalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.journalNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${inlandJournal.effectiveDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandJournal.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandJournal.lienFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandJournal.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandJournal.journalNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-journal.journal-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandJournal.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-journal.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandJournal.journalNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-journal.journal-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(inlandJournal.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(inlandJournal.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandJournal.approvedFlag == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandJournal.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandJournal.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-journal.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandJournal.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-journal.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandJournal.journalNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-journal.journal-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(inlandJournal.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandJournal.cancelledFlag == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandJournal.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandJournal.approvedFlag == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandJournal.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandJournal.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-journal.lien-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
