<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-storage-policy-list: emea storage policy when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Storage Policy" />
</jsp:include>
<div class="qnm-page qnm-emea-storage-policy">
  <h1>Emea Storage Policy</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Policy no</th>
      <th>Storage ref</th>
      <th>Treaty ref</th>
      <th>Sum insured</th>
      <th>Port of discharge</th>
      <th>Status code</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaStoragePolicyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.policyNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaStoragePolicy.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-policy.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStoragePolicy.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-policy.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(emeaStoragePolicy.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaStoragePolicy.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStoragePolicy.netAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStoragePolicy.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaStoragePolicy.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaStoragePolicy.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(emeaStoragePolicy.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${emeaStoragePolicy.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-policy.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStoragePolicy.policyNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-policy.policy-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaStoragePolicy.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(emeaStoragePolicy.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${emeaStoragePolicy.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-policy.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStoragePolicy.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-policy.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaStoragePolicy.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="policyNo">Policy no</label>
    <input type="text" id="policyNo" name="policyNo" value="${fn:escapeXml(emeaStoragePolicy.policyNo)}" />
    <span class="hint"><fmt:message key="hint.policy-no" /></span>
  </div>
  <c:if test="${emeaStoragePolicy.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-policy.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(emeaStoragePolicy.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStoragePolicy.netAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStoragePolicy.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaStoragePolicy.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStoragePolicy.sumInsured == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStoragePolicy.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStoragePolicy.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-policy.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStoragePolicy.policyNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-policy.policy-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(emeaStoragePolicy.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(emeaStoragePolicy.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${emeaStoragePolicy.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-policy.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaStoragePolicy.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStoragePolicy.treatyRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStoragePolicy.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStoragePolicy.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-policy.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(emeaStoragePolicy.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${emeaStoragePolicy.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-policy.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStoragePolicy.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-policy.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStoragePolicy.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-policy.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStoragePolicy.perilCode == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStoragePolicy.perilCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
