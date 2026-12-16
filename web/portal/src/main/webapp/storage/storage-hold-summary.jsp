<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-hold-summary: storage hold when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Hold" />
</jsp:include>
<div class="qnm-page qnm-storage-hold">
  <h1>Storage Hold</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Hold no</th>
      <th>Storage ref</th>
      <th>Net amount</th>
      <th>Contact email</th>
      <th>Treaty ref</th>
      <th>Approved flag</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageHoldList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.holdNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${storageHold.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-hold.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageHold.lineCount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageHold.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageHold.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-hold.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageHold.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-hold.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(storageHold.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageHold.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:if test="${storageHold.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-hold.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageHold.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-hold.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageHold.deductibleAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageHold.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(storageHold.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${storageHold.lineCount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageHold.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageHold.holdNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-hold.hold-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageHold.contactEmail == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageHold.contactEmail}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
