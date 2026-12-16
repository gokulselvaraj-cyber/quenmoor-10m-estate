<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-cancellation-list: hull cancellation for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Cancellation" />
</jsp:include>
<div class="qnm-page qnm-hull-cancellation">
  <h1>Hull Cancellation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cancellation no</th>
      <th>Hull ref</th>
      <th>Contact email</th>
      <th>Settlement date</th>
      <th>Port of discharge</th>
      <th>Lien flag</th>
      <th>Surveyor ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullCancellationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cancellationNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${hullCancellation.priority gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-cancellation.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCancellation.priority == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCancellation.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullCancellation.taxAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCancellation.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCancellation.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-cancellation.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${hullCancellation.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-cancellation.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${hullCancellation.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-cancellation.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(hullCancellation.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${hullCancellation.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-cancellation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${hullCancellation.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-cancellation.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${hullCancellation.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-cancellation.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(hullCancellation.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${hullCancellation.surveyorRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCancellation.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(hullCancellation.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${hullCancellation.lienFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCancellation.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCancellation.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-cancellation.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullCancellation.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:if test="${hullCancellation.priority gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-cancellation.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullCancellation.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${hullCancellation.createdBy == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCancellation.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(hullCancellation.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${hullCancellation.priority == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCancellation.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(hullCancellation.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(hullCancellation.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${hullCancellation.treatyRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCancellation.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCancellation.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-cancellation.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCancellation.lienFlag == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCancellation.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullCancellation.portOfDischarge == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCancellation.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullCancellation.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-cancellation.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullCancellation.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-cancellation.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullCancellation.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-cancellation.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullCancellation.cancellationNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-cancellation.cancellation-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullCancellation.lienFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullCancellation.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(hullCancellation.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${hullCancellation.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-cancellation.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(hullCancellation.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${hullCancellation.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-cancellation.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(hullCancellation.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
