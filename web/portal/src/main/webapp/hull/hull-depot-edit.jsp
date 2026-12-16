<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-depot-edit: hull depot before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Depot" />
</jsp:include>
<div class="qnm-page qnm-hull-depot">
  <h1>Hull Depot</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Depot no</th>
      <th>Hull ref</th>
      <th>Port of discharge</th>
      <th>Remarks</th>
      <th>Quantity</th>
      <th>Deductible amount</th>
      <th>Created ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullDepotList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.depotNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullDepot.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(hullDepot.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${hullDepot.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-depot.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullDepot.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(hullDepot.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${hullDepot.quantity == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullDepot.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(hullDepot.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(hullDepot.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${hullDepot.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-depot.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${hullDepot.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-depot.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(hullDepot.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${hullDepot.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-depot.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(hullDepot.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${hullDepot.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-depot.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(hullDepot.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${hullDepot.lienFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullDepot.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(hullDepot.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${hullDepot.contactEmail == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullDepot.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullDepot.hullRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-depot.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullDepot.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-depot.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(hullDepot.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${hullDepot.remarks == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullDepot.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(hullDepot.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${hullDepot.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-depot.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${hullDepot.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-depot.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullDepot.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${hullDepot.createdTs == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullDepot.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullDepot.remarks == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullDepot.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullDepot.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-depot.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullDepot.sumInsured == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullDepot.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullDepot.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullDepot.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullDepot.depotNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-depot.depot-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullDepot.hullRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullDepot.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullDepot.hullRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-depot.hull-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullDepot.portOfDischarge == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullDepot.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullDepot.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${hullDepot.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-depot.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${hullDepot.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-depot.port-of-discharge.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
