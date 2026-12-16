<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-manifest-summary: hull manifest before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Manifest" />
</jsp:include>
<div class="qnm-page qnm-hull-manifest">
  <h1>Hull Manifest</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Manifest no</th>
      <th>Hull ref</th>
      <th>Status code</th>
      <th>Tax amount</th>
      <th>Quantity</th>
      <th>Gross amount</th>
      <th>Cancelled flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullManifestList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.manifestNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${hullManifest.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-manifest.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${hullManifest.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-manifest.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(hullManifest.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${hullManifest.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-manifest.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullManifest.statusCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullManifest.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullManifest.hullRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-manifest.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullManifest.hullRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-manifest.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullManifest.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-manifest.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="manifestNo">Manifest no</label>
    <input type="text" id="manifestNo" name="manifestNo" value="${fn:escapeXml(hullManifest.manifestNo)}" />
    <span class="hint"><fmt:message key="hint.manifest-no" /></span>
  </div>
  <c:choose>
    <c:when test="${hullManifest.manifestNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullManifest.manifestNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullManifest.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-manifest.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(hullManifest.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${hullManifest.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-manifest.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(hullManifest.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${hullManifest.manifestNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-manifest.manifest-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullManifest.manifestNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-manifest.manifest-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(hullManifest.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${hullManifest.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-manifest.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${hullManifest.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-manifest.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullManifest.quantity == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullManifest.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullManifest.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-manifest.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(hullManifest.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${hullManifest.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-manifest.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullManifest.grossAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullManifest.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullManifest.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-manifest.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(hullManifest.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${hullManifest.manifestNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullManifest.manifestNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullManifest.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-manifest.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${hullManifest.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-manifest.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullManifest.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-manifest.insured-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
