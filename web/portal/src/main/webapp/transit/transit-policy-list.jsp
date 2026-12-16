<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-policy-list: transit policy before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Policy" />
</jsp:include>
<div class="qnm-page qnm-transit-policy">
  <h1>Transit Policy</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Policy no</th>
      <th>Transit ref</th>
      <th>Surveyor ref</th>
      <th>Country code</th>
      <th>Rate pct</th>
      <th>Port of loading</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitPolicyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.policyNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitPolicy.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-policy.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitPolicy.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-policy.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitPolicy.voyageRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPolicy.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(transitPolicy.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(transitPolicy.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitPolicy.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(transitPolicy.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${transitPolicy.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-policy.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(transitPolicy.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${transitPolicy.voyageRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPolicy.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPolicy.policyNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-policy.policy-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitPolicy.surveyorRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPolicy.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitPolicy.ratePct == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPolicy.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPolicy.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-policy.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitPolicy.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-policy.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(transitPolicy.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(transitPolicy.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${transitPolicy.vesselName == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPolicy.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(transitPolicy.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${transitPolicy.surveyorRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPolicy.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPolicy.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-policy.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitPolicy.voyageRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPolicy.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPolicy.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-policy.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitPolicy.netAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPolicy.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitPolicy.countryCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPolicy.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPolicy.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-policy.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitPolicy.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-policy.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitPolicy.netAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPolicy.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitPolicy.voyageRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPolicy.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPolicy.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-policy.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(transitPolicy.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${transitPolicy.taxAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPolicy.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPolicy.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-policy.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitPolicy.vesselName == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPolicy.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPolicy.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-policy.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitPolicy.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-policy.status-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
