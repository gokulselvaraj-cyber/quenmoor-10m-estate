<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-premium-edit: transit premium for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Premium" />
</jsp:include>
<div class="qnm-page qnm-transit-premium">
  <h1>Transit Premium</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Premium no</th>
      <th>Transit ref</th>
      <th>Country code</th>
      <th>Created by</th>
      <th>Sum insured</th>
      <th>Surveyor ref</th>
      <th>Created ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitPremiumList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.premiumNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitPremium.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(transitPremium.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(transitPremium.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${transitPremium.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-premium.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitPremium.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-premium.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitPremium.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-premium.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitPremium.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitPremium.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitPremium.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(transitPremium.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(transitPremium.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(transitPremium.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${transitPremium.brokerRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPremium.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPremium.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-premium.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitPremium.createdBy == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPremium.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(transitPremium.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${transitPremium.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-premium.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitPremium.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-premium.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitPremium.createdBy == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPremium.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPremium.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-premium.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${transitPremium.priority gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-premium.priority.notice" />
    </div>
  </c:if>
  <c:if test="${transitPremium.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-premium.priority.notice" />
    </div>
  </c:if>
  <c:if test="${transitPremium.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-premium.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitPremium.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-premium.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitPremium.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-premium.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitPremium.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-premium.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitPremium.brokerRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPremium.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitPremium.sumInsured == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPremium.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitPremium.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${transitPremium.surveyorRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitPremium.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitPremium.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-premium.created-by.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
