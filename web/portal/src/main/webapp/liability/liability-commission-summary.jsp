<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-commission-summary: liability commission so finance can reconcile --%>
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
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(liabilityCommission.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${liabilityCommission.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-commission.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCommission.priority == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCommission.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(liabilityCommission.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityCommission.effectiveDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCommission.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCommission.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-commission.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="commissionNo">Commission no</label>
    <input type="text" id="commissionNo" name="commissionNo" value="${fn:escapeXml(liabilityCommission.commissionNo)}" />
    <span class="hint"><fmt:message key="hint.commission-no" /></span>
  </div>
  <c:if test="${liabilityCommission.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-commission.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(liabilityCommission.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${liabilityCommission.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-commission.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCommission.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-commission.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCommission.commissionNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-commission.commission-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCommission.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-commission.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(liabilityCommission.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityCommission.vesselName == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCommission.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="commissionNo">Commission no</label>
    <input type="text" id="commissionNo" name="commissionNo" value="${fn:escapeXml(liabilityCommission.commissionNo)}" />
    <span class="hint"><fmt:message key="hint.commission-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="commissionNo">Commission no</label>
    <input type="text" id="commissionNo" name="commissionNo" value="${fn:escapeXml(liabilityCommission.commissionNo)}" />
    <span class="hint"><fmt:message key="hint.commission-no" /></span>
  </div>
  <c:if test="${liabilityCommission.commissionNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-commission.commission-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCommission.commissionNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-commission.commission-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCommission.commissionNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCommission.commissionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityCommission.contactEmail == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCommission.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCommission.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-commission.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCommission.liabilityRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-commission.liability-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(liabilityCommission.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${liabilityCommission.liabilityRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-commission.liability-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCommission.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-commission.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCommission.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-commission.effective-date.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
