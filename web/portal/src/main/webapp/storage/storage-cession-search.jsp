<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-cession-search: storage cession for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Cession" />
</jsp:include>
<div class="qnm-page qnm-storage-cession">
  <h1>Storage Cession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cession no</th>
      <th>Storage ref</th>
      <th>Approved flag</th>
      <th>Reserve amount</th>
      <th>Currency code</th>
      <th>Status code</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageCessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cessionNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${storageCession.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-cession.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCession.storageRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCession.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(storageCession.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCession.storageRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCession.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cessionNo">Cession no</label>
    <input type="text" id="cessionNo" name="cessionNo" value="${fn:escapeXml(storageCession.cessionNo)}" />
    <span class="hint"><fmt:message key="hint.cession-no" /></span>
  </div>
  <c:if test="${storageCession.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-cession.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${storageCession.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-cession.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(storageCession.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCession.approvedFlag == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCession.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCession.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-cession.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCession.currencyCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCession.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCession.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-cession.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageCession.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-cession.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(storageCession.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${storageCession.cessionNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-cession.cession-no.notice" />
    </div>
  </c:if>
  <c:if test="${storageCession.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-cession.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageCession.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-cession.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCession.reserveAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCession.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(storageCession.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCession.cessionNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCession.cessionNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cessionNo">Cession no</label>
    <input type="text" id="cessionNo" name="cessionNo" value="${fn:escapeXml(storageCession.cessionNo)}" />
    <span class="hint"><fmt:message key="hint.cession-no" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCession.grossWeightKg == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCession.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCession.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-cession.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageCession.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-cession.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageCession.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:if test="${storageCession.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-cession.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageCession.cessionNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-cession.cession-no.notice" />
    </div>
  </c:if>
  <c:if test="${storageCession.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-cession.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageCession.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-cession.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCession.storageRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCession.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageCession.statusCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCession.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageCession.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCession.currencyCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCession.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageCession.currencyCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCession.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCession.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-cession.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageCession.cessionNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-cession.cession-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
