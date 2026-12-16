<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-peril-detail: storage peril after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Peril" />
</jsp:include>
<div class="qnm-page qnm-storage-peril">
  <h1>Storage Peril</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Peril no</th>
      <th>Storage ref</th>
      <th>Net amount</th>
      <th>Tax amount</th>
      <th>Quantity</th>
      <th>Line count</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storagePerilList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.perilNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(storagePeril.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(storagePeril.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${storagePeril.updatedTs == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePeril.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storagePeril.perilNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-peril.peril-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storagePeril.quantity == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePeril.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storagePeril.lineCount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePeril.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storagePeril.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-peril.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${storagePeril.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-peril.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${storagePeril.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-peril.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storagePeril.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-peril.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storagePeril.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-peril.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storagePeril.remarks gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-peril.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${storagePeril.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-peril.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storagePeril.lineCount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePeril.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storagePeril.quantity == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePeril.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storagePeril.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-peril.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storagePeril.remarks == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePeril.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storagePeril.quantity == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePeril.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storagePeril.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-peril.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(storagePeril.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${storagePeril.quantity == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePeril.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storagePeril.quantity gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-peril.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${storagePeril.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-peril.settlement-date.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
