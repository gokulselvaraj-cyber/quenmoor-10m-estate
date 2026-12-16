<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-cession-summary: storage cession before it reaches the ledger --%>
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
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(storageCession.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${storageCession.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-cession.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCession.approvedFlag == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCession.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(storageCession.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(storageCession.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${storageCession.cessionNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-cession.cession-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(storageCession.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${storageCession.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-cession.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageCession.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-cession.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${storageCession.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-cession.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageCession.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-cession.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cessionNo">Cession no</label>
    <input type="text" id="cessionNo" name="cessionNo" value="${fn:escapeXml(storageCession.cessionNo)}" />
    <span class="hint"><fmt:message key="hint.cession-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(storageCession.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCession.createdTs == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCession.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageCession.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCession.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCession.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-cession.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCession.statusCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCession.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCession.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-cession.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(storageCession.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${storageCession.storageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-cession.storage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCession.currencyCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCession.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCession.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-cession.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(storageCession.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${storageCession.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-cession.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(storageCession.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${storageCession.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-cession.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageCession.cessionNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-cession.cession-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCession.currencyCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCession.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageCession.effectiveDate == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCession.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCession.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-cession.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${storageCession.cessionNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-cession.cession-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCession.grossWeightKg == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCession.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCession.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-cession.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageCession.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-cession.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(storageCession.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
