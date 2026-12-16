<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-recovery-edit: storage recovery so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Recovery" />
</jsp:include>
<div class="qnm-page qnm-storage-recovery">
  <h1>Storage Recovery</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Recovery no</th>
      <th>Storage ref</th>
      <th>Treaty ref</th>
      <th>Gross amount</th>
      <th>Country code</th>
      <th>Port of discharge</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageRecoveryList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.recoveryNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${storageRecovery.insuredName == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRecovery.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageRecovery.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-recovery.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageRecovery.treatyRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRecovery.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageRecovery.containerCount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRecovery.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageRecovery.storageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-recovery.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageRecovery.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-recovery.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${storageRecovery.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-recovery.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageRecovery.storageRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRecovery.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageRecovery.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-recovery.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(storageRecovery.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${storageRecovery.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-recovery.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${storageRecovery.recoveryNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-recovery.recovery-no.notice" />
    </div>
  </c:if>
  <c:if test="${storageRecovery.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-recovery.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${storageRecovery.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-recovery.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(storageRecovery.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${storageRecovery.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-recovery.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${storageRecovery.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-recovery.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(storageRecovery.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="recoveryNo">Recovery no</label>
    <input type="text" id="recoveryNo" name="recoveryNo" value="${fn:escapeXml(storageRecovery.recoveryNo)}" />
    <span class="hint"><fmt:message key="hint.recovery-no" /></span>
  </div>
  <c:if test="${storageRecovery.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-recovery.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(storageRecovery.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${storageRecovery.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-recovery.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(storageRecovery.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(storageRecovery.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${storageRecovery.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-recovery.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageRecovery.portOfLoading == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRecovery.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(storageRecovery.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(storageRecovery.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(storageRecovery.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${storageRecovery.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-recovery.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageRecovery.effectiveDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRecovery.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageRecovery.reserveAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRecovery.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageRecovery.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-recovery.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${storageRecovery.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-recovery.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(storageRecovery.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${storageRecovery.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-recovery.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(storageRecovery.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(storageRecovery.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${storageRecovery.reserveAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRecovery.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageRecovery.recoveryNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-recovery.recovery-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
