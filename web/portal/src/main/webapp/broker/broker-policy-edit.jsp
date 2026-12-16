<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-policy-edit: broker policy so finance can reconcile --%>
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
  <c:if test="${brokerPolicy.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-policy.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPolicy.cargoClass == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPolicy.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerPolicy.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-policy.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPolicy.remarks == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPolicy.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(brokerPolicy.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${brokerPolicy.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-policy.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(brokerPolicy.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${brokerPolicy.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-policy.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPolicy.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-policy.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPolicy.netAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPolicy.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerPolicy.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-policy.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(brokerPolicy.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
