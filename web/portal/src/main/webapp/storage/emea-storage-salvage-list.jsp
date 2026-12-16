<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-storage-salvage-list: emea storage salvage for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Storage Salvage" />
</jsp:include>
<div class="qnm-page qnm-emea-storage-salvage">
  <h1>Emea Storage Salvage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Salvage no</th>
      <th>Storage ref</th>
      <th>Updated ts</th>
      <th>Treaty ref</th>
      <th>Reserve amount</th>
      <th>Sum insured</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaStorageSalvageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.salvageNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaStorageSalvage.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-salvage.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(emeaStorageSalvage.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaStorageSalvage.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageSalvage.storageRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageSalvage.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageSalvage.salvageNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-salvage.salvage-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageSalvage.storageRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageSalvage.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageSalvage.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-salvage.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageSalvage.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-salvage.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageSalvage.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-salvage.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageSalvage.reserveAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageSalvage.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageSalvage.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-salvage.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaStorageSalvage.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaStorageSalvage.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageSalvage.quantity == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageSalvage.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaStorageSalvage.taxAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageSalvage.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(emeaStorageSalvage.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageSalvage.createdTs == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageSalvage.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageSalvage.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-salvage.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageSalvage.treatyRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageSalvage.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageSalvage.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-salvage.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageSalvage.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-salvage.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageSalvage.storageRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-salvage.storage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageSalvage.createdTs == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageSalvage.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaStorageSalvage.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${emeaStorageSalvage.storageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-salvage.storage-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
