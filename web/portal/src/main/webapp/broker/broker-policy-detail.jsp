<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-policy-detail: broker policy for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Policy" />
</jsp:include>
<div class="qnm-page qnm-broker-policy">
  <h1>Broker Policy</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Policy no</th>
      <th>Broker ref</th>
      <th>Status code</th>
      <th>Created by</th>
      <th>Expiry date</th>
      <th>Sum insured</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerPolicyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.policyNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${brokerPolicy.netAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPolicy.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="policyNo">Policy no</label>
    <input type="text" id="policyNo" name="policyNo" value="${fn:escapeXml(brokerPolicy.policyNo)}" />
    <span class="hint"><fmt:message key="hint.policy-no" /></span>
  </div>
  <c:if test="${brokerPolicy.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-policy.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(brokerPolicy.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${brokerPolicy.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-policy.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(brokerPolicy.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerPolicy.expiryDate == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPolicy.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerPolicy.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-policy.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPolicy.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-policy.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPolicy.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-policy.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPolicy.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-policy.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPolicy.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-policy.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPolicy.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-policy.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPolicy.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-policy.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPolicy.sumInsured == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPolicy.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerPolicy.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-policy.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPolicy.policyNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPolicy.policyNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
