<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-insured-search: hull insured after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Insured" />
</jsp:include>
<div class="qnm-page qnm-hull-insured">
  <h1>Hull Insured</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Insured no</th>
      <th>Hull ref</th>
      <th>Updated ts</th>
      <th>Remarks</th>
      <th>Container count</th>
      <th>Quantity</th>
      <th>Expiry date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullInsuredList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.insuredNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${hullInsured.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-insured.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullInsured.hullRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-insured.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullInsured.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-insured.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullInsured.hullRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-insured.hull-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullInsured.quantity == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullInsured.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullInsured.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-insured.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${hullInsured.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-insured.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(hullInsured.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(hullInsured.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${hullInsured.remarks gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-insured.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullInsured.containerCount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullInsured.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullInsured.updatedTs == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullInsured.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullInsured.updatedTs == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullInsured.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullInsured.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-insured.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${hullInsured.insuredNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-insured.insured-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullInsured.updatedTs == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullInsured.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullInsured.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-insured.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(hullInsured.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullInsured.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${hullInsured.updatedTs == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullInsured.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullInsured.insuredNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-insured.insured-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullInsured.remarks == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullInsured.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullInsured.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(hullInsured.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(hullInsured.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(hullInsured.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${hullInsured.containerCount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullInsured.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(hullInsured.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${hullInsured.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-insured.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullInsured.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${hullInsured.updatedTs == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullInsured.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(hullInsured.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${hullInsured.lienFlag == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullInsured.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullInsured.insuredNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-insured.insured-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
