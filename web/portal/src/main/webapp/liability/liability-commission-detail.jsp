<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-commission-detail: liability commission before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Commission" />
</jsp:include>
<div class="qnm-page qnm-liability-commission">
  <h1>Liability Commission</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Commission no</th>
      <th>Liability ref</th>
      <th>Reserve amount</th>
      <th>Contact email</th>
      <th>Surveyor ref</th>
      <th>Insured name</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityCommissionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.commissionNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${liabilityCommission.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-commission.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCommission.commissionNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-commission.commission-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCommission.contactEmail == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCommission.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(liabilityCommission.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(liabilityCommission.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityCommission.priority == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCommission.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(liabilityCommission.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${liabilityCommission.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-commission.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCommission.commissionNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-commission.commission-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCommission.commissionNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCommission.commissionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCommission.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-commission.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCommission.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-commission.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCommission.commissionNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-commission.commission-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCommission.effectiveDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCommission.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityCommission.createdBy == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCommission.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityCommission.priority == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCommission.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCommission.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-commission.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCommission.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-commission.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCommission.liabilityRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-commission.liability-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCommission.vesselName == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCommission.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(liabilityCommission.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${liabilityCommission.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-commission.effective-date.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
