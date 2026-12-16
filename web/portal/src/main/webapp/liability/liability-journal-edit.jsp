<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-journal-edit: liability journal for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Journal" />
</jsp:include>
<div class="qnm-page qnm-liability-journal">
  <h1>Liability Journal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Journal no</th>
      <th>Liability ref</th>
      <th>Expiry date</th>
      <th>Vessel name</th>
      <th>Net amount</th>
      <th>Contact email</th>
      <th>Cancelled flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityJournalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.journalNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="journalNo">Journal no</label>
    <input type="text" id="journalNo" name="journalNo" value="${fn:escapeXml(liabilityJournal.journalNo)}" />
    <span class="hint"><fmt:message key="hint.journal-no" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityJournal.contactEmail == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityJournal.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityJournal.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-journal.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityJournal.liabilityRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityJournal.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityJournal.liabilityRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-journal.liability-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityJournal.expiryDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityJournal.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(liabilityJournal.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(liabilityJournal.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${liabilityJournal.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-journal.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityJournal.liabilityRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-journal.liability-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityJournal.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-journal.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityJournal.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityJournal.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityJournal.deductibleAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityJournal.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityJournal.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-journal.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityJournal.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-journal.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(liabilityJournal.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${liabilityJournal.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-journal.cancelled-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
