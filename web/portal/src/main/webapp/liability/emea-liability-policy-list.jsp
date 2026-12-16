<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-liability-policy-list: emea liability policy once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Liability Policy" />
</jsp:include>
<div class="qnm-page qnm-emea-liability-policy">
  <h1>Emea Liability Policy</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Policy no</th>
      <th>Liability ref</th>
      <th>Net amount</th>
      <th>Effective date</th>
      <th>Broker ref</th>
      <th>Contact email</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaLiabilityPolicyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.policyNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaLiabilityPolicy.surveyorRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityPolicy.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(emeaLiabilityPolicy.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaLiabilityPolicy.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaLiabilityPolicy.cancelledFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityPolicy.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaLiabilityPolicy.netAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityPolicy.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaLiabilityPolicy.effectiveDate == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityPolicy.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilityPolicy.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-policy.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityPolicy.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-policy.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityPolicy.updatedTs == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityPolicy.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilityPolicy.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-policy.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityPolicy.effectiveDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityPolicy.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(emeaLiabilityPolicy.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${emeaLiabilityPolicy.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-policy.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityPolicy.policyNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-policy.policy-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityPolicy.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-policy.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityPolicy.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-policy.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaLiabilityPolicy.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${emeaLiabilityPolicy.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-policy.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityPolicy.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-policy.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityPolicy.liabilityRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-policy.liability-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityPolicy.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-policy.contact-email.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
