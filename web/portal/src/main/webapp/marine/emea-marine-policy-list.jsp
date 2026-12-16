<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-marine-policy-list: emea marine policy for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Marine Policy" />
</jsp:include>
<div class="qnm-page qnm-emea-marine-policy">
  <h1>Emea Marine Policy</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Policy no</th>
      <th>Marine ref</th>
      <th>Contact email</th>
      <th>Country code</th>
      <th>Priority</th>
      <th>Effective date</th>
      <th>Port of discharge</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaMarinePolicyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.policyNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaMarinePolicy.marineRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarinePolicy.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaMarinePolicy.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaMarinePolicy.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(emeaMarinePolicy.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${emeaMarinePolicy.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-policy.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarinePolicy.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-policy.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarinePolicy.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-policy.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarinePolicy.marineRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-policy.marine-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarinePolicy.createdBy == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarinePolicy.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaMarinePolicy.contactEmail == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarinePolicy.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="policyNo">Policy no</label>
    <input type="text" id="policyNo" name="policyNo" value="${fn:escapeXml(emeaMarinePolicy.policyNo)}" />
    <span class="hint"><fmt:message key="hint.policy-no" /></span>
  </div>
  <c:if test="${emeaMarinePolicy.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-policy.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarinePolicy.priority == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarinePolicy.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarinePolicy.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-policy.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(emeaMarinePolicy.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaMarinePolicy.perilCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarinePolicy.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(emeaMarinePolicy.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${emeaMarinePolicy.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-policy.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarinePolicy.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-policy.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarinePolicy.policyNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-policy.policy-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarinePolicy.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-policy.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarinePolicy.contactEmail == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarinePolicy.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaMarinePolicy.contactEmail == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarinePolicy.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaMarinePolicy.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaMarinePolicy.marineRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarinePolicy.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(emeaMarinePolicy.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${emeaMarinePolicy.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-policy.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarinePolicy.policyNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-policy.policy-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarinePolicy.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-policy.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarinePolicy.effectiveDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarinePolicy.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(emeaMarinePolicy.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${emeaMarinePolicy.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-policy.port-of-discharge.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
