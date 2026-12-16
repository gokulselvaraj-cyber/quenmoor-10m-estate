<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-insured-edit: hull insured when the surveyor report arrives --%>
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
  <c:if test="${hullInsured.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-insured.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${hullInsured.hullRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-insured.hull-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullInsured.expiryDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullInsured.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullInsured.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-insured.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(hullInsured.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(hullInsured.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${hullInsured.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-insured.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullInsured.remarks == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullInsured.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullInsured.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-insured.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${hullInsured.insuredNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-insured.insured-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullInsured.quantity gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-insured.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullInsured.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(hullInsured.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${hullInsured.insuredNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-insured.insured-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredNo">Insured no</label>
    <input type="text" id="insuredNo" name="insuredNo" value="${fn:escapeXml(hullInsured.insuredNo)}" />
    <span class="hint"><fmt:message key="hint.insured-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullInsured.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(hullInsured.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${hullInsured.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-insured.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(hullInsured.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(hullInsured.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullInsured.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${hullInsured.hullRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullInsured.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullInsured.quantity gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-insured.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullInsured.hullRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullInsured.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullInsured.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-insured.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${hullInsured.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-insured.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullInsured.hullRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-insured.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullInsured.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-insured.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${hullInsured.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-insured.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(hullInsured.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
