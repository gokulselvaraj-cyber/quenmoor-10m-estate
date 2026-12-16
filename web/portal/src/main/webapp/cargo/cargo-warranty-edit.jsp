<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-warranty-edit: cargo warranty for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Warranty" />
</jsp:include>
<div class="qnm-page qnm-cargo-warranty">
  <h1>Cargo Warranty</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Warranty no</th>
      <th>Cargo ref</th>
      <th>Gross amount</th>
      <th>Quantity</th>
      <th>Line count</th>
      <th>Created ts</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoWarrantyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.warrantyNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${cargoWarranty.voyageRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoWarranty.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(cargoWarranty.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoWarranty.voyageRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoWarranty.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoWarranty.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-warranty.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoWarranty.cargoRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-warranty.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoWarranty.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-warranty.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoWarranty.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-warranty.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${cargoWarranty.warrantyNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-warranty.warranty-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoWarranty.contactEmail == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoWarranty.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(cargoWarranty.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${cargoWarranty.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-warranty.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoWarranty.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-warranty.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(cargoWarranty.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(cargoWarranty.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoWarranty.createdTs == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoWarranty.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(cargoWarranty.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoWarranty.quantity == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoWarranty.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoWarranty.contactEmail == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoWarranty.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="warrantyNo">Warranty no</label>
    <input type="text" id="warrantyNo" name="warrantyNo" value="${fn:escapeXml(cargoWarranty.warrantyNo)}" />
    <span class="hint"><fmt:message key="hint.warranty-no" /></span>
  </div>
  <c:if test="${cargoWarranty.warrantyNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-warranty.warranty-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(cargoWarranty.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoWarranty.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoWarranty.countryCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoWarranty.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoWarranty.warrantyNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-warranty.warranty-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
