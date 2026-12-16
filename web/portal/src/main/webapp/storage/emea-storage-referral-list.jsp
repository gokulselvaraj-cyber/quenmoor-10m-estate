<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-storage-referral-list: emea storage referral so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Storage Referral" />
</jsp:include>
<div class="qnm-page qnm-emea-storage-referral">
  <h1>Emea Storage Referral</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Referral no</th>
      <th>Storage ref</th>
      <th>Port of loading</th>
      <th>Port of discharge</th>
      <th>Country code</th>
      <th>Contact email</th>
      <th>Treaty ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaStorageReferralList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.referralNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaStorageReferral.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-referral.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(emeaStorageReferral.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageReferral.portOfLoading == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageReferral.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(emeaStorageReferral.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${emeaStorageReferral.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-referral.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(emeaStorageReferral.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${emeaStorageReferral.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-referral.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaStorageReferral.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${emeaStorageReferral.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-referral.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageReferral.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-referral.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageReferral.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-referral.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(emeaStorageReferral.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${emeaStorageReferral.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-referral.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaStorageReferral.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageReferral.deductibleAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageReferral.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaStorageReferral.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageReferral.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageReferral.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-referral.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(emeaStorageReferral.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${emeaStorageReferral.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-referral.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageReferral.priority == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageReferral.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageReferral.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-referral.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageReferral.contactEmail == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageReferral.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageReferral.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-referral.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaStorageReferral.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(emeaStorageReferral.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${emeaStorageReferral.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-referral.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageReferral.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-referral.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaStorageReferral.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageReferral.voyageRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageReferral.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(emeaStorageReferral.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
