<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-storage-recovery-list: emea storage recovery after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Storage Recovery" />
</jsp:include>
<div class="qnm-page qnm-emea-storage-recovery">
  <h1>Emea Storage Recovery</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Recovery no</th>
      <th>Storage ref</th>
      <th>Peril code</th>
      <th>Approved flag</th>
      <th>Surveyor ref</th>
      <th>Sum insured</th>
      <th>Cancelled flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaStorageRecoveryList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.recoveryNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaStorageRecovery.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-recovery.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageRecovery.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-recovery.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaStorageRecovery.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageRecovery.storageRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageRecovery.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaStorageRecovery.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${emeaStorageRecovery.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-recovery.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageRecovery.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-recovery.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageRecovery.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-recovery.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageRecovery.storageRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-recovery.storage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageRecovery.sumInsured == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageRecovery.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaStorageRecovery.sumInsured == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageRecovery.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaStorageRecovery.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(emeaStorageRecovery.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${emeaStorageRecovery.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-recovery.surveyor-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
