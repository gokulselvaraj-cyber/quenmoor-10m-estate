<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-referral-detail: storage referral after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Referral" />
</jsp:include>
<div class="qnm-page qnm-storage-referral">
  <h1>Storage Referral</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Referral no</th>
      <th>Storage ref</th>
      <th>Surveyor ref</th>
      <th>Insured name</th>
      <th>Created by</th>
      <th>Cancelled flag</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageReferralList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.referralNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${storageReferral.contactEmail == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageReferral.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageReferral.storageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-referral.storage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageReferral.contactEmail == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageReferral.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageReferral.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-referral.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageReferral.cancelledFlag == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageReferral.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageReferral.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-referral.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageReferral.netAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageReferral.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageReferral.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-referral.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageReferral.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-referral.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageReferral.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-referral.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${storageReferral.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-referral.deductible-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
